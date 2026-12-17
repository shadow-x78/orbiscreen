use std::sync::atomic::AtomicBool;
use std::sync::Arc;
use std::time::{Duration, Instant};

use evdi::device_node::DeviceNodeStatus;
use evdi::prelude::*;
use thiserror::Error;
use tracing::{info, instrument, warn};

pub const OPEN_MODE_TIMEOUT: Duration = Duration::from_secs(3);
pub const UPDATE_BUFFER_TIMEOUT: Duration = Duration::from_millis(250);
pub const EVDI_STALL_REPORT_AFTER: Duration = Duration::from_secs(5);
const MAX_EVDI_REFRESH_HZ: u32 = 240;

#[derive(Debug, Error)]
pub enum DisplayError {
    #[error("evdi kernel module is not installed")]
    KernelModuleMissing,
    #[error("evdi kernel module is older than the linked libevdi requires")]
    KernelModuleOutdated,
    #[error("no evdi device node is available (try running with root to call evdi_device_add)")]
    NoDeviceNode,
    #[error("failed to open evdi device node: {0}")]
    OpenDevice(String),
    #[error("timed out waiting for the compositor to publish a mode")]
    ModeTimeout,
    #[error("evdi event channel closed")]
    ChannelClosed,
    #[error("no evdi buffer registered: {0}")]
    NoBuffer(String),
    #[error("unsupported evdi pixel format: {0}")]
    UnsupportedFormat(String),
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub struct VirtualDisplaySpec {
    pub width: u32,
    pub height: u32,
    pub refresh_rate_hz: u32,
}

impl VirtualDisplaySpec {
    pub const FULL_HD_60: Self = Self {
        width: 1920,
        height: 1080,
        refresh_rate_hz: 60,
    };
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum DisplayStatus {
    Compatible,
    Outdated,
    KernelModuleMissing,
    NoDeviceNode,
}

#[instrument]
pub fn probe() -> DisplayStatus {
    match evdi::check_kernel_mod() {
        KernelModStatus::Compatible => match DeviceNode::list_available() {
            Ok(nodes) if !nodes.is_empty() => DisplayStatus::Compatible,
            _ => DisplayStatus::NoDeviceNode,
        },
        KernelModStatus::Outdated => DisplayStatus::Outdated,
        KernelModStatus::NotInstalled => DisplayStatus::KernelModuleMissing,
    }
}

fn device_config_for(spec: VirtualDisplaySpec) -> DeviceConfig {
    if spec == VirtualDisplaySpec::FULL_HD_60 {
        DeviceConfig::sample()
    } else {
        DeviceConfig::new(
            build_edid(spec.width, spec.height, spec.refresh_rate_hz),
            spec.width,
            spec.height,
        )
    }
}

struct FramePacer {
    interval: Duration,
    next: Instant,
}

impl FramePacer {
    fn new(refresh_rate_hz: u32) -> Self {
        Self::starting_at(refresh_rate_hz, Instant::now())
    }

    fn starting_at(refresh_rate_hz: u32, now: Instant) -> Self {
        let hz = refresh_rate_hz.clamp(1, MAX_EVDI_REFRESH_HZ);
        let interval = Duration::from_nanos(1_000_000_000u64 / u64::from(hz));
        Self {
            interval,
            next: now,
        }
    }

    fn interval(&self) -> Duration {
        self.interval
    }

    fn delay_until_next(&mut self, now: Instant) -> Option<Duration> {
        if self.next > now {
            let delay = self.next - now;
            self.next = self.next.checked_add(self.interval).unwrap_or(now);
            Some(delay)
        } else {
            self.next = now.checked_add(self.interval).unwrap_or(now);
            None
        }
    }

    async fn wait_next(&mut self) {
        if let Some(delay) = self.delay_until_next(Instant::now()) {
            tokio::time::sleep(delay).await;
        }
    }
}

#[derive(Debug, Clone)]
pub struct OwnedFrame {
    pub width: u32,
    pub height: u32,
    pub data: Vec<u8>,
}

impl OwnedFrame {
    pub fn size_in_bytes(width: u32, height: u32) -> usize {
        (width as usize)
            .checked_mul(height as usize)
            .and_then(|v| v.checked_mul(4))
            .unwrap_or(usize::MAX)
    }
}

fn pick_node() -> Result<(DeviceNode, u32), DisplayError> {
    let id = std::fs::read_dir("/dev/dri")
        .map_err(|e| DisplayError::OpenDevice(format!("/dev/dri: {e:?}")))?
        .flatten()
        .filter_map(|entry| {
            let name = entry.file_name().into_string().ok()?;
            let id = name.strip_prefix("card")?.parse::<i32>().ok()?;
            (DeviceNode::new(id).status() == DeviceNodeStatus::Available).then_some(id)
        })
        .max()
        .ok_or(DisplayError::NoDeviceNode)?;
    Ok((DeviceNode::new(id), id as u32))
}

#[allow(missing_debug_implementations)]
pub struct VirtualDisplay {
    handle: Handle,
    buffer_id: BufferId,
    device_index: u32,
    buffer_mode: Mode,
    timeout_logged: std::sync::atomic::AtomicBool,
}

impl VirtualDisplay {
    #[instrument(skip_all, fields(width = spec.width, height = spec.height))]
    #[allow(unsafe_code)]
    pub async fn open(spec: VirtualDisplaySpec) -> Result<Self, DisplayError> {
        match probe() {
            DisplayStatus::KernelModuleMissing => return Err(DisplayError::KernelModuleMissing),
            DisplayStatus::Outdated => return Err(DisplayError::KernelModuleOutdated),
            _ => {}
        }

        let (node, device_index) = pick_node()?;
        info!(node = ?node, card = device_index, "Opening evdi device node");
        #[allow(unsafe_code)]
        let unconnected =
            unsafe { node.open() }.map_err(|e| DisplayError::OpenDevice(format!("{e:?}")))?;

        let cfg = device_config_for(spec);
        let mut handle = unconnected.connect(&cfg);

        let mode = handle
            .events
            .await_mode(OPEN_MODE_TIMEOUT)
            .await
            .map_err(|e| match e {
                evdi::events::AwaitEventError::Timeout => DisplayError::ModeTimeout,
                evdi::events::AwaitEventError::ChannelClosed => DisplayError::ChannelClosed,
            })?;
        info!(?mode, "evdi mode established");

        let buffer_id = handle.new_buffer(&mode);
        Ok(Self {
            handle,
            buffer_id,
            device_index,
            buffer_mode: mode,
            timeout_logged: std::sync::atomic::AtomicBool::new(false),
        })
    }

    pub fn device_index(&self) -> u32 {
        self.device_index
    }

    pub fn current_mode(&self) -> Option<Mode> {
        self.handle.events.current_mode()
    }

    pub fn actual_dimensions(&self) -> (u32, u32) {
        (self.buffer_mode.width, self.buffer_mode.height)
    }

    pub async fn next_frame(&mut self) -> Result<Option<OwnedFrame>, DisplayError> {
        let Some(current) = self.current_mode() else {
            return Ok(None);
        };
        if current.width != self.buffer_mode.width || current.height != self.buffer_mode.height {
            info!(
                from = ?self.buffer_mode,
                to = ?current,
                "evdi mode change: reallocating buffer"
            );
            self.handle.unregister_buffer(self.buffer_id);
            self.buffer_id = self.handle.new_buffer(&current);
            self.buffer_mode = current;
        }

        match self
            .handle
            .request_update(self.buffer_id, UPDATE_BUFFER_TIMEOUT)
            .await
        {
            Ok(()) => {}
            Err(evdi::handle::RequestUpdateError::AwaitUpdate(
                evdi::events::AwaitEventError::Timeout,
            )) => {
                if !self
                    .timeout_logged
                    .swap(true, std::sync::atomic::Ordering::Relaxed)
                {
                    tracing::debug!(
                        "evdi buffer update timed out after {:?}; the compositor is not \
                         drawing on the virtual connector yet. Further timeouts stay silent \
                         until a frame arrives",
                        UPDATE_BUFFER_TIMEOUT
                    );
                }
                return Ok(None);
            }
            Err(evdi::handle::RequestUpdateError::AwaitUpdate(
                evdi::events::AwaitEventError::ChannelClosed,
            )) => return Err(DisplayError::ChannelClosed),
            Err(evdi::handle::RequestUpdateError::UnregisteredBuffer) => {
                return Err(DisplayError::NoBuffer(
                    "registered buffer was unregistered by the kernel".into(),
                ))
            }
        }

        let buffer = self
            .handle
            .get_buffer(self.buffer_id)
            .ok_or(DisplayError::NoBuffer("registered buffer vanished".into()))?;
        let width = buffer.width as u32;
        let height = buffer.height as u32;
        to_tight_bgra(
            buffer.bytes(),
            buffer.stride as u32,
            width,
            height,
            self.buffer_mode.pixel_format,
        )
        .map(|frame| {
            self.timeout_logged
                .store(false, std::sync::atomic::Ordering::Relaxed);
            Some(frame)
        })
    }

    pub fn drm_connector_name(&self) -> String {
        format!("DVI-I-{}", self.device_index + 1)
    }
}

fn to_tight_bgra(
    bytes: &[u8],
    stride: u32,
    width: u32,
    height: u32,
    pixel_format: Result<drm_fourcc::DrmFourcc, evdi::UnrecognizedFourcc>,
) -> Result<OwnedFrame, DisplayError> {
    let expected = OwnedFrame::size_in_bytes(width, height);
    match pixel_format {
        Ok(drm_fourcc::DrmFourcc::Xrgb8888)
        | Ok(drm_fourcc::DrmFourcc::Argb8888)
        | Ok(drm_fourcc::DrmFourcc::Xbgr8888)
        | Ok(drm_fourcc::DrmFourcc::Abgr8888) => {
            let swap_red_blue = matches!(
                pixel_format,
                Ok(drm_fourcc::DrmFourcc::Xbgr8888) | Ok(drm_fourcc::DrmFourcc::Abgr8888)
            );
            let mut data = vec![0u8; expected];
            if !orbiscreen_core::frame::assemble_bgra_rows(
                &mut data,
                bytes,
                width,
                height,
                stride,
                swap_red_blue,
                false,
            ) {
                return Err(DisplayError::NoBuffer(format!(
                    "framebuffer truncated: need {} B, have {}",
                    stride as usize * height as usize,
                    bytes.len()
                )));
            }
            Ok(OwnedFrame {
                width,
                height,
                data,
            })
        }
        Ok(drm_fourcc::DrmFourcc::Rgb565) => {
            let data = orbiscreen_core::frame::bgra_from_rgb565(bytes, stride, width, height)
                .ok_or_else(|| DisplayError::NoBuffer("framebuffer truncated".into()))?;
            Ok(OwnedFrame {
                width,
                height,
                data,
            })
        }
        Ok(other) => Err(DisplayError::UnsupportedFormat(other.to_string())),
        Err(e) => Err(DisplayError::UnsupportedFormat(format!(
            "unknown fourcc: {e:?}"
        ))),
    }
}

#[derive(Debug, Clone)]
pub struct EvdiPumpInfo {
    pub width: u32,
    pub height: u32,
    pub connector: String,
    pub device_index: u32,
}

#[allow(missing_debug_implementations)]
pub struct EvdiFramePump {
    rx: tokio::sync::mpsc::Receiver<OwnedFrame>,
    stop: Arc<AtomicBool>,
    info: EvdiPumpInfo,
    thread: Option<std::thread::JoinHandle<()>>,
}

impl EvdiFramePump {
    pub fn spawn(spec: VirtualDisplaySpec) -> Result<Self, DisplayError> {
        let (done_tx, done_rx) = std::sync::mpsc::channel::<Result<EvdiPumpInfo, DisplayError>>();
        let (frames_tx, frames_rx) = tokio::sync::mpsc::channel::<OwnedFrame>(1);
        let stop = Arc::new(AtomicBool::new(false));
        let stop_for_thread = Arc::clone(&stop);

        let thread = std::thread::Builder::new()
            .name("orbiscreen-evdi-pump".into())
            .spawn(move || {
                let runtime = match tokio::runtime::Builder::new_current_thread()
                    .enable_all()
                    .build()
                {
                    Ok(runtime) => runtime,
                    Err(e) => {
                        let _ = done_tx.send(Err(DisplayError::OpenDevice(format!(
                            "evdi pump current-thread runtime: {e}"
                        ))));
                        return;
                    }
                };
                runtime.block_on(async move {
                    let mut display = match VirtualDisplay::open(spec).await {
                        Ok(display) => display,
                        Err(e) => {
                            let _ = done_tx.send(Err(e));
                            return;
                        }
                    };
                    let (width, height) = display.actual_dimensions();
                    let info = EvdiPumpInfo {
                        width,
                        height,
                        connector: display.drm_connector_name(),
                        device_index: display.device_index(),
                    };
                    let _ = done_tx.send(Ok(info));

                    let mut pacer = FramePacer::new(spec.refresh_rate_hz);
                    info!(
                        refresh_hz = spec.refresh_rate_hz.clamp(1, MAX_EVDI_REFRESH_HZ),
                        interval_ms = pacer.interval().as_secs_f64() * 1000.0,
                        "evdi frame pacing active"
                    );
                    let opened_at = std::time::Instant::now();
                    let connector_name = display.drm_connector_name();
                    let mut frames_seen: u64 = 0;
                    let mut stall_reported = false;
                    loop {
                        if stop_for_thread.load(std::sync::atomic::Ordering::Relaxed) {
                            break;
                        }
                        pacer.wait_next().await;
                        if stop_for_thread.load(std::sync::atomic::Ordering::Relaxed) {
                            break;
                        }
                        match display.next_frame().await {
                            Ok(Some(frame)) => {
                                frames_seen += 1;
                                if frames_tx.send(frame).await.is_err() {
                                    break;
                                }
                            }
                            Ok(None) => {
                                if frames_seen == 0
                                    && !stall_reported
                                    && opened_at.elapsed() >= EVDI_STALL_REPORT_AFTER
                                {
                                    stall_reported = true;
                                    warn!(
                                        connector = %connector_name,
                                        "the evdi connector exists but the compositor has not \
                                         drawn on it for {:?}; enable the virtual output in the \
                                         display settings (COSMIC Settings > Displays, or \
                                         kscreen-doctor for KDE) so it starts scanning out",
                                        opened_at.elapsed()
                                    );
                                }
                            }
                            Err(e @ (DisplayError::ChannelClosed | DisplayError::NoBuffer(_))) => {
                                warn!("evdi frame source ended terminally: {e}");
                                break;
                            }
                            Err(e) => {
                                warn!("evdi frame error: {e}");
                                tokio::time::sleep(std::time::Duration::from_millis(50)).await;
                            }
                        }
                    }
                });
            })
            .map_err(|e| DisplayError::OpenDevice(format!("spawn pump thread: {e}")))?;

        let info = match done_rx.recv_timeout(Duration::from_secs(10)) {
            Ok(Ok(info)) => info,
            Ok(Err(e)) => {
                stop.store(true, std::sync::atomic::Ordering::Relaxed);
                let _ = thread.join();
                return Err(e);
            }
            Err(_) => {
                stop.store(true, std::sync::atomic::Ordering::Relaxed);
                let _ = thread.join();
                return Err(DisplayError::ModeTimeout);
            }
        };

        Ok(Self {
            rx: frames_rx,
            stop,
            info,
            thread: Some(thread),
        })
    }

    pub async fn next_frame(&mut self) -> Option<OwnedFrame> {
        self.rx.recv().await
    }

    pub fn info(&self) -> &EvdiPumpInfo {
        &self.info
    }

    pub fn actual_dimensions(&self) -> (u32, u32) {
        (self.info.width, self.info.height)
    }
}

impl Drop for EvdiFramePump {
    fn drop(&mut self) {
        self.stop.store(true, std::sync::atomic::Ordering::Relaxed);
        if let Some(handle) = self.thread.take() {
            let _ = handle.join();
        }
    }
}

fn build_edid(width: u32, height: u32, refresh_rate_hz: u32) -> [u8; 128] {
    assert!((8..=4095).contains(&width));
    assert!(
        width.is_multiple_of(8),
        "CVT-RB width must be divisible by 8"
    );
    assert!((1..=4095).contains(&height));
    assert!((1..=255).contains(&refresh_rate_hz));

    const HV_FACTOR: u64 = 1_000;
    const CLOCK_STEP_KHZ: u64 = 250;
    const MIN_VBLANK_US: u64 = 460;
    const RB_H_BLANK: u32 = 160;
    const RB_H_SYNC: u32 = 32;
    const RB_V_FRONT_PORCH: u32 = 3;
    const MIN_V_BACK_PORCH: u32 = 6;

    let h_active = width;

    let h_blank = RB_H_BLANK;
    let h_total = h_active + h_blank;
    let h_sync_offset = RB_H_BLANK / 2 - RB_H_SYNC;
    let h_sync_width = RB_H_SYNC;

    let v_sync_width = if height.is_multiple_of(3) && height * 4 / 3 == h_active {
        4
    } else if height.is_multiple_of(9) && height * 16 / 9 == h_active {
        5
    } else if height.is_multiple_of(10) && height * 16 / 10 == h_active {
        6
    } else if (height.is_multiple_of(4) && height * 5 / 4 == h_active)
        || (height.is_multiple_of(9) && height * 15 / 9 == h_active)
    {
        7
    } else {
        10
    };

    let refresh = refresh_rate_hz as u64;
    let numerator = HV_FACTOR * 1_000_000 - MIN_VBLANK_US * HV_FACTOR * refresh;
    let denominator = height as u64 * refresh;
    assert!(numerator > 0 && denominator > 0);

    let h_period = numerator / denominator;
    assert!(h_period > 0);

    let min_v_blank = RB_V_FRONT_PORCH + v_sync_width + MIN_V_BACK_PORCH;
    let v_blank = ((MIN_VBLANK_US * HV_FACTOR) / h_period + 1).max(min_v_blank as u64) as u32;

    let v_sync_offset = RB_V_FRONT_PORCH;
    let v_total = height + v_blank;

    let mut pixel_clock_khz = (h_total as u64 * HV_FACTOR * 1_000) / h_period;
    pixel_clock_khz -= pixel_clock_khz % CLOCK_STEP_KHZ;

    let pixel_clock_hz = pixel_clock_khz * 1_000;
    let pixel_clock = (pixel_clock_khz / 10) as u16;

    assert!((1..=655_350_000).contains(&pixel_clock_hz));
    assert!(h_total <= 4095 && v_total <= 4095);

    let h_sync_hz = pixel_clock_hz / h_total as u64;
    assert!(h_sync_hz <= 255_000);

    let mut edid = [0u8; 128];

    edid[0..8].copy_from_slice(&[0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00]);
    edid[8..10].copy_from_slice(b"OB");
    edid[10..12].copy_from_slice(&[0x53, 0x01]);
    edid[12..16].copy_from_slice(&[1, 2, 3, 4]);
    edid[16] = 1;
    edid[17] = 36;
    edid[18..20].copy_from_slice(&[1, 4]);

    edid[20] = 0x80;
    edid[21] = 0;
    edid[22] = 0;
    edid[23] = 0x78;
    edid[24] = 0x0A;

    edid[54] = (pixel_clock & 0xFF) as u8;
    edid[55] = (pixel_clock >> 8) as u8;

    edid[56] = (h_active & 0xFF) as u8;
    edid[57] = (h_blank & 0xFF) as u8;
    edid[58] = (((h_active >> 8) & 0x0F) << 4 | ((h_blank >> 8) & 0x0F)) as u8;

    edid[59] = (height & 0xFF) as u8;
    edid[60] = (v_blank & 0xFF) as u8;
    edid[61] = (((height >> 8) & 0x0F) << 4 | ((v_blank >> 8) & 0x0F)) as u8;

    edid[62] = h_sync_offset as u8;
    edid[63] = h_sync_width as u8;

    edid[64] = ((v_sync_offset & 0x0F) << 4 | (v_sync_width & 0x0F)) as u8;

    edid[65] = (((h_sync_offset >> 8) & 0x03) << 6
        | ((h_sync_width >> 8) & 0x03) << 4
        | ((v_sync_offset >> 4) & 0x03) << 2
        | ((v_sync_width >> 4) & 0x03)) as u8;

    edid[66] = 0;
    edid[67] = 0;
    edid[68] = 0;
    edid[69] = 0;
    edid[70] = 0;

    edid[71] = 0x1A;

    edid[75] = 0xFD;
    edid[77] = refresh_rate_hz.min(30) as u8;
    edid[78] = refresh_rate_hz as u8;
    edid[79] = 30;
    edid[80] = h_sync_hz.div_ceil(1000) as u8;
    edid[81] = pixel_clock_hz.div_ceil(10_000_000).min(255) as u8;

    edid[93] = 0xFC;
    let name = b"Orbiscreen";
    for (i, byte) in name.iter().enumerate() {
        edid[95 + i] = *byte;
    }
    for byte in edid[95 + name.len()..108].iter_mut() {
        *byte = 0x0A;
    }

    let checksum = edid[..127]
        .iter()
        .fold(0u8, |sum, byte| sum.wrapping_add(*byte));
    edid[127] = 0u8.wrapping_sub(checksum);

    edid
}

#[cfg(test)]
mod tests {
    use super::*;

    fn xrgb_frame(width: u32, height: u32, stride: usize) -> Vec<u8> {
        let mut bytes = vec![0u8; height as usize * stride];
        for row in 0..height as usize {
            for col in 0..width as usize {
                let off = row * stride + col * 4;
                bytes[off] = 10;
                bytes[off + 1] = 20;
                bytes[off + 2] = 30;
            }
        }
        bytes
    }

    #[test]
    fn spec_full_hd_60_has_expected_dimensions() {
        let s = VirtualDisplaySpec::FULL_HD_60;
        assert_eq!(s.width, 1920);
        assert_eq!(s.height, 1080);
        assert_eq!(s.refresh_rate_hz, 60);
    }

    fn edid_dtd_u16(edid: &[u8; 128], offset: usize) -> u16 {
        u16::from_le_bytes([edid[offset], edid[offset + 1]])
    }

    fn edid_h_active(edid: &[u8; 128]) -> u16 {
        edid[56] as u16 | (((edid[58] & 0xF0) as u16) << 4)
    }

    fn edid_h_blank(edid: &[u8; 128]) -> u16 {
        edid[57] as u16 | (((edid[58] & 0x0F) as u16) << 8)
    }

    fn edid_v_active(edid: &[u8; 128]) -> u16 {
        edid[59] as u16 | (((edid[61] & 0xF0) as u16) << 4)
    }

    fn edid_v_blank(edid: &[u8; 128]) -> u16 {
        edid[60] as u16 | (((edid[61] & 0x0F) as u16) << 8)
    }

    #[test]
    fn edid_matepad_native_timing_matches_cvt_rb_v1() {
        let edid = build_edid(2456, 1600, 120);

        assert_eq!(edid_dtd_u16(&edid, 54), 53_150);

        assert_eq!(edid_h_active(&edid), 2456);
        assert_eq!(edid_h_blank(&edid), 160);
        assert_eq!(edid_v_active(&edid), 1600);
        assert_eq!(edid_v_blank(&edid), 94);

        assert_eq!(edid[62], 48);
        assert_eq!(edid[63], 32);

        assert_eq!(edid[64] >> 4, 3);
        assert_eq!(edid[64] & 0x0F, 10);

        assert_eq!(edid[71], 0x1A);

        let checksum: u8 = edid.iter().fold(0u8, |sum, byte| sum.wrapping_add(*byte));
        assert_eq!(checksum, 0);
    }

    #[test]
    fn edid_1080p_has_valid_cvt_rb_v1_timing() {
        let edid = build_edid(1920, 1080, 60);

        assert_eq!(edid_dtd_u16(&edid, 54), 13_850);
        assert_eq!(edid_h_active(&edid), 1920);
        assert_eq!(edid_h_blank(&edid), 160);
        assert_eq!(edid_v_active(&edid), 1080);
        assert_eq!(edid_v_blank(&edid), 31);
        assert_eq!(edid[64] & 0x0F, 5);

        let sum: u8 = edid.iter().fold(0u8, |a, b| a.wrapping_add(*b));
        assert_eq!(sum, 0, "EDID checksum must be zero");
    }

    #[test]
    fn edid_4k_has_valid_cvt_rb_v1_timing() {
        let edid = build_edid(3840, 2160, 60);

        assert_eq!(edid_dtd_u16(&edid, 54), 53_300);
        assert_eq!(edid_h_active(&edid), 3840);
        assert_eq!(edid_h_blank(&edid), 160);
        assert_eq!(edid_v_active(&edid), 2160);
        assert_eq!(edid_v_blank(&edid), 62);
        assert_eq!(edid[64] & 0x0F, 5);

        let sum: u8 = edid.iter().fold(0u8, |a, b| a.wrapping_add(*b));
        assert_eq!(sum, 0, "EDID checksum must be zero");
    }

    #[test]
    fn edid_header_magic_is_present() {
        let edid = build_edid(1280, 720, 60);
        assert_eq!(
            &edid[..8],
            &[0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00]
        );
    }

    #[test]
    fn device_config_for_1080p_uses_sample() {
        let cfg = device_config_for(VirtualDisplaySpec::FULL_HD_60);
        assert_eq!(cfg.width_pixels, 1920);
        assert_eq!(cfg.height_pixels, 1080);
    }

    #[test]
    fn device_config_for_other_resolution_synthesizes() {
        let cfg = device_config_for(VirtualDisplaySpec {
            width: 2560,
            height: 1440,
            refresh_rate_hz: 60,
        });
        assert_eq!(cfg.width_pixels, 2560);
        assert_eq!(cfg.height_pixels, 1440);
        assert_eq!(cfg.edid().len(), 128);
    }

    #[test]
    fn probe_is_safe_without_evdi_loaded() {
        let _ = probe();
    }

    #[test]
    fn to_tight_bgra_removes_stride_padding() {
        let bytes = xrgb_frame(2, 2, 12);
        let frame =
            to_tight_bgra(&bytes, 12, 2, 2, Ok(drm_fourcc::DrmFourcc::Xrgb8888)).expect("convert");
        assert_eq!(frame.width, 2);
        assert_eq!(frame.height, 2);
        assert_eq!(frame.data.len(), 16);
        assert_eq!(&frame.data[0..4], &[10, 20, 30, 0]);
    }

    #[test]
    fn to_tight_bgra_accepts_abgr8888() {
        let bytes = [0x11u8, 0x22, 0x33, 0x44];
        let frame =
            to_tight_bgra(&bytes, 4, 1, 1, Ok(drm_fourcc::DrmFourcc::Abgr8888)).expect("convert");
        assert_eq!(&frame.data[0..4], &[0x33, 0x22, 0x11, 0x44]);
    }

    #[test]
    fn to_tight_bgra_swaps_xbgr8888() {
        let bytes = [0x11u8, 0x22, 0x33, 0x00];
        let frame =
            to_tight_bgra(&bytes, 4, 1, 1, Ok(drm_fourcc::DrmFourcc::Xbgr8888)).expect("convert");
        assert_eq!(&frame.data[0..4], &[0x33, 0x22, 0x11, 0x00]);
    }

    #[test]
    fn to_tight_bgra_keeps_argb8888_byte_order() {
        let bytes = [0x11u8, 0x22, 0x33, 0xFF];
        let frame =
            to_tight_bgra(&bytes, 4, 1, 1, Ok(drm_fourcc::DrmFourcc::Argb8888)).expect("convert");
        assert_eq!(&frame.data[0..4], &[0x11, 0x22, 0x33, 0xFF]);
    }

    #[test]
    fn to_tight_bgra_tolerates_unpadded_stride() {
        let bytes = xrgb_frame(4, 3, 16);
        let frame =
            to_tight_bgra(&bytes, 16, 4, 3, Ok(drm_fourcc::DrmFourcc::Xrgb8888)).expect("convert");
        assert_eq!(frame.data.len(), OwnedFrame::size_in_bytes(4, 3));
    }

    #[test]
    fn to_tight_bgra_rejects_truncated_buffer() {
        let bytes = vec![0u8; 8];
        let result = to_tight_bgra(&bytes, 8, 4, 2, Ok(drm_fourcc::DrmFourcc::Xrgb8888));
        assert!(result.is_err());
    }

    #[test]
    fn to_tight_bgra_converts_rgb565() {
        let bytes = [0xFF, 0xFF];
        let frame =
            to_tight_bgra(&bytes, 2, 1, 1, Ok(drm_fourcc::DrmFourcc::Rgb565)).expect("convert");
        assert_eq!(frame.data, vec![0xFF, 0xFF, 0xFF, 0xFF]);
    }

    #[test]
    fn frame_pacer_uses_requested_refresh_interval() {
        let base = Instant::now();
        assert_eq!(
            FramePacer::starting_at(30, base).interval(),
            Duration::from_nanos(33_333_333)
        );
        assert_eq!(
            FramePacer::starting_at(60, base).interval(),
            Duration::from_nanos(16_666_666)
        );
    }

    #[test]
    fn frame_pacer_clamps_invalid_and_excessive_refresh_rates() {
        let base = Instant::now();
        assert_eq!(
            FramePacer::starting_at(0, base).interval(),
            Duration::from_secs(1)
        );
        assert_eq!(
            FramePacer::starting_at(1000, base).interval(),
            Duration::from_nanos(1_000_000_000 / 240)
        );
    }

    #[test]
    fn frame_pacer_waits_for_the_next_slot() {
        let base = Instant::now();
        let mut pacer = FramePacer::starting_at(30, base);
        assert_eq!(pacer.delay_until_next(base), None);
        assert_eq!(
            pacer.delay_until_next(base + Duration::from_millis(5)),
            Some(Duration::from_nanos(28_333_333))
        );
    }

    #[test]
    fn frame_pacer_resyncs_without_burst_after_a_stall() {
        let base = Instant::now();
        let mut pacer = FramePacer::starting_at(30, base);
        assert_eq!(pacer.delay_until_next(base), None);
        assert_eq!(
            pacer.delay_until_next(base + Duration::from_millis(250)),
            None
        );
        assert_eq!(
            pacer.delay_until_next(base + Duration::from_millis(255)),
            Some(Duration::from_nanos(28_333_333))
        );
    }
}
