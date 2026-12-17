use std::sync::Arc;

use orbiscreen_encode::{EncodedChunk, Encoder};
use orbiscreen_input::{InputInjector, PointerEvent, StylusEvent, TouchEvent};
use orbiscreen_transport::{H264Packet, IncomingInput};
use tokio::sync::mpsc;

pub fn spawn_idr_pump(
    mut idr_rx: mpsc::Receiver<()>,
    encoder: Arc<Encoder>,
) -> tokio::task::JoinHandle<()> {
    tokio::spawn(async move {
        while idr_rx.recv().await.is_some() {
            encoder.request_keyframe();
        }
    })
}

pub fn scale_point(
    x: f64,
    y: f64,
    target_w: u32,
    target_h: u32,
    source_w: u32,
    source_h: u32,
) -> (f64, f64) {
    if !x.is_finite() || !y.is_finite() {
        return (0.0, 0.0);
    }
    let x = (x * f64::from(target_w) / f64::from(source_w.max(1))).clamp(0.0, f64::from(target_w));
    let y = (y * f64::from(target_h) / f64::from(source_h.max(1))).clamp(0.0, f64::from(target_h));
    (x, y)
}

pub async fn dispatch_input(
    injector: &mut InputInjector,
    event: IncomingInput,
    scale: impl Fn(f64, f64) -> (f64, f64),
) {
    match event {
        IncomingInput::Pointer(pointer) => {
            let pointer = match pointer {
                PointerEvent::Move { x, y } => {
                    let (x, y) = scale(x, y);
                    PointerEvent::Move { x, y }
                }
                other => other,
            };
            let _ = injector.inject_pointer(pointer).await;
        }
        IncomingInput::Key(key) => {
            let _ = injector.inject_key(key).await;
        }
        IncomingInput::Stylus(stylus) => {
            let stylus = match stylus {
                StylusEvent::Pressure { x, y, pressure } => {
                    let (x, y) = scale(x, y);
                    StylusEvent::Pressure { x, y, pressure }
                }
                StylusEvent::Tilt {
                    x,
                    y,
                    pressure,
                    tilt_x_deg,
                    tilt_y_deg,
                } => {
                    let (x, y) = scale(x, y);
                    StylusEvent::Tilt {
                        x,
                        y,
                        pressure,
                        tilt_x_deg,
                        tilt_y_deg,
                    }
                }
                other => other,
            };
            let _ = injector.inject_stylus(stylus).await;
        }
        IncomingInput::Touch(touch) => {
            let (x, y) = scale(touch.x, touch.y);
            let _ = injector.inject_touch(TouchEvent { x, y, ..touch }).await;
        }
        IncomingInput::RawPointer { x, y } => {
            let (x, y) = scale(x, y);
            let _ = injector.inject_pointer(PointerEvent::Move { x, y }).await;
        }
        IncomingInput::Resize { width, height } => {
            injector.resize(width, height);
        }
    }
}

#[derive(Debug, Default)]
pub struct TimestampBase {
    base: Option<u64>,
}

impl TimestampBase {
    pub fn normalize(&mut self, chunk: EncodedChunk) -> H264Packet {
        let base = *self.base.get_or_insert(chunk.pts_ns);
        H264Packet {
            bytes: chunk.bytes,
            is_keyframe: chunk.is_keyframe,
            pts_ns: chunk.pts_ns.saturating_sub(base),
        }
    }
}

use std::future::Future;
use std::sync::atomic::{AtomicU64, Ordering};
use std::time::{Duration, Instant};

use orbiscreen_core::frame_pool::PooledFrameBuffer;
use orbiscreen_encode::EncodeError;
use tokio::sync::watch;
use tracing::{debug, error, info, warn};

pub struct CaptureFrame {
    pub width: u32,
    pub height: u32,
    pub data: PooledFrameBuffer,
}

impl std::fmt::Debug for CaptureFrame {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("CaptureFrame")
            .field("width", &self.width)
            .field("height", &self.height)
            .field("data_len", &self.data.len())
            .finish()
    }
}

#[derive(Debug)]
pub enum SourceOutcome {
    Frame(CaptureFrame),
    Retryable(String),
    Parked,
    Ended,
}

pub trait CaptureSource {
    fn next_frame(&mut self) -> impl Future<Output = SourceOutcome> + Send;
    fn is_ended(&self) -> bool;
    fn backend_name(&self) -> &'static str;
}

#[derive(Debug)]
pub struct CapturePumpConfig {
    pub refresh_hz: Option<u32>,
    pub shutdown: Option<watch::Receiver<bool>>,
    pub frame_count: Option<Arc<AtomicU64>>,
}

struct CaptureTiming {
    started: Instant,
    last_pts_ns: u64,
    frame_interval_ns: Option<u64>,
    next_target_ns: u64,
}

impl CaptureTiming {
    fn new(refresh_hz: Option<u32>) -> Self {
        Self {
            started: Instant::now(),
            last_pts_ns: 0,
            frame_interval_ns: refresh_hz.map(|hz| 1_000_000_000u64 / u64::from(hz.max(1))),
            next_target_ns: 0,
        }
    }

    fn now_ns(&self) -> u64 {
        u64::try_from(self.started.elapsed().as_nanos()).unwrap_or(u64::MAX)
    }

    fn pts_ns(&mut self, now_ns: u64) -> u64 {
        let pts_ns = now_ns.max(self.last_pts_ns.saturating_add(1_000));
        self.last_pts_ns = pts_ns;
        pts_ns
    }

    fn next_delay_ns(&mut self, now_ns: u64) -> Option<u64> {
        let interval = self.frame_interval_ns?;
        let target_ns = if self.next_target_ns == 0 {
            now_ns.saturating_add(interval)
        } else {
            let scheduled_ns = self.next_target_ns.saturating_add(interval);
            if scheduled_ns > now_ns {
                scheduled_ns
            } else {
                now_ns.saturating_add(interval)
            }
        };
        self.next_target_ns = target_ns;
        target_ns.checked_sub(now_ns)
    }

    async fn pace(&mut self, now_ns: u64) {
        let Some(sleep_ns) = self.next_delay_ns(now_ns) else {
            return;
        };
        if sleep_ns > 1_000_000 {
            tokio::time::sleep(Duration::from_nanos(sleep_ns)).await;
        }
    }
}

#[derive(Debug)]
pub struct CaptureProbe {
    frames: u64,
    black: u64,
    window_start: Instant,
    reported_black: bool,
    reported_first: bool,
}

impl Default for CaptureProbe {
    fn default() -> Self {
        Self::new()
    }
}

impl CaptureProbe {
    pub fn new() -> Self {
        Self {
            frames: 0,
            black: 0,
            window_start: Instant::now(),
            reported_black: false,
            reported_first: false,
        }
    }

    pub fn note(&mut self, frame: &CaptureFrame, backend: &str) {
        self.frames = self.frames.saturating_add(1);
        let is_black = frame_looks_black(&frame.data);
        if is_black {
            self.black = self.black.saturating_add(1);
        }
        if !self.reported_first {
            self.reported_first = true;
            info!(
                backend,
                width = frame.width,
                height = frame.height,
                bytes = frame.data.len(),
                black = is_black,
                "first captured frame"
            );
        }
        if self.window_start.elapsed() < Duration::from_secs(5) {
            return;
        }
        let frames = self.frames;
        let black = self.black;
        info!(backend, frames, black, "capture probe over the last 5s");
        if frames > 0 && black == frames && !self.reported_black {
            self.reported_black = true;
            warn!(
                backend,
                "every captured frame is black; the compositor is drawing nothing on the captured surface, so the encoder is streaming a black image"
            );
        }
        self.frames = 0;
        self.black = 0;
        self.window_start = Instant::now();
    }
}

pub fn frame_looks_black(data: &[u8]) -> bool {
    let pixels = data.len() / 4;
    if pixels == 0 {
        return true;
    }
    let step = (pixels / 4096).max(1);
    let mut index = 0usize;
    let mut sampled = 0usize;
    let mut lit = 0usize;
    while index < pixels {
        let offset = index * 4;
        if data[offset].max(data[offset + 1]).max(data[offset + 2]) >= 8 {
            lit += 1;
        }
        sampled += 1;
        index += step;
    }
    sampled > 0 && lit * 200 < sampled
}

const KEEPALIVE: Duration = Duration::from_secs(1);

fn store_keepalive_frame(
    keepalive: &mut Option<(u32, u32, Vec<u8>)>,
    width: u32,
    height: u32,
    data: &[u8],
) {
    match keepalive {
        Some((w, h, buf)) if buf.len() == data.len() => {
            buf.copy_from_slice(data);
            *w = width;
            *h = height;
        }
        _ => *keepalive = Some((width, height, data.to_vec())),
    }
}

pub async fn run_capture_pump<S: CaptureSource + Send>(
    source: &mut S,
    encoder: Arc<Encoder>,
    mut config: CapturePumpConfig,
) {
    let mut timing = CaptureTiming::new(config.refresh_hz);
    let mut keepalive_frame: Option<(u32, u32, Vec<u8>)> = None;
    let mut probe = CaptureProbe::new();

    loop {
        if let Some(shutdown) = &config.shutdown {
            if *shutdown.borrow() {
                break;
            }
        }
        let result = match config.shutdown.as_mut() {
            Some(shutdown) => tokio::select! {
                _ = shutdown.changed() => break,
                result = tokio::time::timeout(KEEPALIVE, source.next_frame()) => result,
            },
            None => tokio::time::timeout(KEEPALIVE, source.next_frame()).await,
        };

        match result {
            Err(_elapsed) => {
                if source.is_ended() {
                    error!(
                        backend = source.backend_name(),
                        "capture source ended without delivering a frame; stopping capture pump"
                    );
                    break;
                }
                let Some((width, height, data)) = &keepalive_frame else {
                    continue;
                };
                let now_ns = timing.now_ns();
                let pts_ns = timing.pts_ns(now_ns);
                if let Err(e) = encoder.push_frame(data, *width, *height, pts_ns) {
                    match e {
                        EncodeError::Flushing | EncodeError::Eos => {
                            debug!("keepalive frame push ignored during pipeline shutdown ({e})");
                            break;
                        }
                        _ => {
                            warn!(
                                "keepalive frame push rejected ({}x{}, {} B): {e}",
                                width,
                                height,
                                data.len()
                            );
                        }
                    }
                }
                timing.pace(now_ns).await;
            }
            Ok(SourceOutcome::Frame(frame)) => {
                if let Some(count) = &config.frame_count {
                    count.fetch_add(1, Ordering::Relaxed);
                }
                probe.note(&frame, source.backend_name());
                store_keepalive_frame(&mut keepalive_frame, frame.width, frame.height, &frame.data);
                let now_ns = timing.now_ns();
                let pts_ns = timing.pts_ns(now_ns);
                let data_len = frame.data.len();
                if let Err(e) =
                    encoder.push_frame_owned(frame.data, frame.width, frame.height, pts_ns)
                {
                    match e {
                        EncodeError::Flushing | EncodeError::Eos => {
                            debug!("frame push ignored during pipeline shutdown ({e})");
                            break;
                        }
                        _ => {
                            warn!(
                                "frame push rejected ({}x{}, {} B): {e}",
                                frame.width, frame.height, data_len
                            );
                        }
                    }
                }
                timing.pace(now_ns).await;
            }
            Ok(SourceOutcome::Parked) => {
                tokio::time::sleep(Duration::from_millis(100)).await;
            }
            Ok(SourceOutcome::Retryable(e)) => {
                if source.is_ended() {
                    error!(
                        backend = source.backend_name(),
                        "capture source ended terminally ({e}); stopping capture pump"
                    );
                    break;
                }
                warn!(backend = source.backend_name(), "capture error: {e}");
                tokio::time::sleep(Duration::from_millis(50)).await;
            }
            Ok(SourceOutcome::Ended) => {
                error!(
                    backend = source.backend_name(),
                    "frame source ended; stopping capture pump"
                );
                break;
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn chunk(pts_ns: u64) -> EncodedChunk {
        EncodedChunk {
            bytes: vec![1, 2, 3],
            is_keyframe: true,
            pts_ns,
        }
    }

    #[test]
    fn scale_point_maps_into_the_target_extent() {
        assert_eq!(
            scale_point(960.0, 540.0, 1920, 1080, 1920, 1080),
            (960.0, 540.0)
        );
        assert_eq!(
            scale_point(960.0, 540.0, 1280, 720, 1920, 1080),
            (640.0, 360.0)
        );
        assert_eq!(
            scale_point(-10.0, 5000.0, 1920, 1080, 1920, 1080),
            (0.0, 1080.0)
        );
        assert_eq!(
            scale_point(f64::NAN, 1.0, 1920, 1080, 1920, 1080),
            (0.0, 0.0)
        );
    }

    #[test]
    fn timestamp_base_normalizes_the_first_packet_to_zero() {
        let mut base = TimestampBase::default();
        assert_eq!(base.normalize(chunk(1_000)).pts_ns, 0);
        assert_eq!(base.normalize(chunk(1_500)).pts_ns, 500);
        assert_eq!(base.normalize(chunk(2_000)).pts_ns, 1_000);
    }

    #[test]
    fn timestamp_base_never_underflows_on_out_of_order_packets() {
        let mut base = TimestampBase::default();
        assert_eq!(base.normalize(chunk(2_000)).pts_ns, 0);
        assert_eq!(base.normalize(chunk(1_000)).pts_ns, 0);
    }

    #[test]
    fn capture_timing_paces_at_the_requested_refresh_rate() {
        let mut timing = CaptureTiming::new(Some(30));
        assert_eq!(timing.next_delay_ns(0), Some(33_333_333));
        assert_eq!(timing.next_delay_ns(40_000_000), Some(26_666_666));
        assert_eq!(timing.next_delay_ns(66_666_666), Some(33_333_333));
    }

    #[test]
    fn capture_timing_resyncs_after_a_stall_without_bursting() {
        let mut timing = CaptureTiming::new(Some(30));
        assert_eq!(timing.next_delay_ns(0), Some(33_333_333));
        assert_eq!(timing.next_delay_ns(10_000_000_000), Some(33_333_333));
        assert_eq!(timing.next_delay_ns(10_033_333_333), Some(33_333_333));
    }

    #[test]
    fn capture_timing_can_be_disabled() {
        let mut timing = CaptureTiming::new(None);
        assert_eq!(timing.next_delay_ns(123_456), None);
    }

    #[test]
    fn keepalive_frame_reuses_its_buffer_for_same_size_frames() {
        let mut keepalive = None;
        store_keepalive_frame(&mut keepalive, 2, 2, &[1, 2, 3, 4]);
        let ptr = keepalive.as_ref().unwrap().2.as_ptr();
        store_keepalive_frame(&mut keepalive, 4, 1, &[5, 6, 7, 8]);
        let (w, h, buf) = keepalive.as_ref().unwrap();
        assert_eq!((*w, *h), (4, 1));
        assert_eq!(buf.as_ptr(), ptr);
        assert_eq!(buf, &[5, 6, 7, 8]);
        store_keepalive_frame(&mut keepalive, 2, 2, &[9, 10]);
        assert_eq!(keepalive.as_ref().unwrap().2, vec![9, 10]);
    }
}
