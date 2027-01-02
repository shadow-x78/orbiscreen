pub mod client_display;
pub mod dbus;
pub mod host_state;
pub mod pipeline;
pub mod ui;
pub mod update;

use std::path::{Path, PathBuf};
use std::process::ExitCode;
use std::sync::Arc;

use clap::{Parser, Subcommand};
use orbiscreen_capture::wlr_virtual_output::{VirtualOutputSpec, WlrootsVirtualOutput};
use orbiscreen_capture::CaptureSession;
use orbiscreen_core::session::{Capabilities, CapturePreference, CaptureStep};
use orbiscreen_core::{dump_config, load_config, Config};
use orbiscreen_display::{DisplayStatus, EvdiFramePump, VirtualDisplaySpec};
use orbiscreen_encode::{EncodeParams, Encoder};
use orbiscreen_input::{InputInjector, VirtualTouchscreenSpec};
use orbiscreen_transport::{H264Packet, ServerConfig, Stats, Transport};
use tokio::sync::mpsc;
use tracing::{error, info, warn, Level};
use tracing_subscriber::EnvFilter;

#[derive(Parser, Debug)]
#[command(
    name = "orbiscreen",
    author = "shadow-x78 <https://github.com/shadow-x78/orbiscreen>",
    about = "Turn any Android device into a second monitor for Linux",
    long_about = "Orbiscreen turns Android tablets and phones into an extended secondary display\n\
                  for Linux (Wayland & X11) with ultra-low latency, hardware encoding, and\n\
                  reverse touch and stylus control.",
    after_help = "Written by shadow-x78 <https://github.com/shadow-x78/orbiscreen>",
    after_long_help = "Written by shadow-x78 <https://github.com/shadow-x78/orbiscreen>",
    styles = ui::clap_styles(),
    disable_version_flag = true,
)]
struct Cli {
    #[arg(
        short = 'V',
        long = "version",
        action = clap::ArgAction::SetTrue,
        global = true,
        help = "Print detailed version card and developer information"
    )]
    version: bool,

    #[arg(
        short,
        long,
        global = true,
        value_name = "FILE",
        help = "Path to a custom configuration TOML file"
    )]
    config: Option<PathBuf>,

    #[arg(short, long, action = clap::ArgAction::Count, global = true, help = "Increase logging verbosity (-v for debug, -vv for trace)")]
    verbose: u8,

    #[command(subcommand)]
    command: Option<Command>,
}

#[derive(Subcommand, Debug)]
enum Command {
    #[command(
        about = "Start the Orbiscreen daemon and begin streaming",
        alias = "up"
    )]
    Start {
        #[arg(long, help = "Disable mDNS network service broadcasting")]
        no_mdns: bool,

        #[arg(short, long, help = "Run in background as a systemd user service")]
        daemon: bool,

        #[arg(
            long,
            value_name = "PIXELS",
            help = "Virtual display width for this run (e.g. 1280)"
        )]
        width: Option<u32>,

        #[arg(
            long,
            alias = "hieght",
            value_name = "PIXELS",
            help = "Virtual display height for this run (e.g. 800)"
        )]
        height: Option<u32>,

        #[arg(
            long,
            value_name = "HZ",
            help = "Virtual display refresh rate for this run (e.g. 60)"
        )]
        fps: Option<u32>,
    },
    #[command(about = "Stop the running Orbiscreen daemon", alias = "down")]
    Stop,
    #[command(about = "Query the live status dashboard of the daemon")]
    Status {
        #[arg(long, help = "Output status information in raw JSON format")]
        json: bool,
    },
    #[command(about = "Inspect and configure virtual display properties")]
    Display {
        #[command(subcommand)]
        action: Option<DisplayAction>,
    },
    #[command(
        about = "List connected Android USB devices and active clients",
        alias = "clients"
    )]
    Devices {
        #[arg(long, help = "Output devices list in JSON format")]
        json: bool,
    },
    #[command(
        about = "Review, accept or reject device pairing requests",
        alias = "pairing"
    )]
    Pair {
        #[command(subcommand)]
        action: Option<PairAction>,
    },
    #[command(about = "Manage per-device display layout and mirror profiles")]
    Profile {
        #[command(subcommand)]
        action: Option<ProfileAction>,
    },
    #[command(about = "Run comprehensive system diagnostics and check compatibility")]
    Doctor {
        #[arg(long, help = "Output diagnostic report in JSON format")]
        json: bool,
        #[arg(
            long,
            help = "Attempt automatic installation of missing drivers and tools"
        )]
        fix: bool,
        #[arg(long, help = "Answer yes to all interactive prompts during fix")]
        yes: bool,
    },
    #[command(about = "Manage background systemd service lifecycle")]
    Service {
        #[command(subcommand)]
        action: ServiceAction,
    },
    #[command(about = "Launch the desktop dashboard GUI control center")]
    Gui,
    #[command(about = "Display version, developer, and system details")]
    Version {
        #[arg(long, help = "Output version details in raw JSON format")]
        json: bool,
    },
    #[command(about = "Check whether a newer Orbiscreen release is available")]
    Update {
        #[arg(long, help = "Output update information in raw JSON format")]
        json: bool,
    },
}

#[derive(Subcommand, Debug)]
enum PairAction {
    #[command(about = "Show pending pairing requests and paired devices")]
    List,
    #[command(about = "Accept a pairing request (defaults to the newest one)")]
    Approve {
        #[arg(
            value_name = "ID",
            help = "Request id from `orbiscreen pair list` (omit for the newest request)"
        )]
        id: Option<String>,
    },
    #[command(about = "Reject a pairing request (defaults to the newest one)")]
    Deny {
        #[arg(
            value_name = "ID",
            help = "Request id from `orbiscreen pair list` (omit for the newest request)"
        )]
        id: Option<String>,
    },
    #[command(about = "Revoke an already paired device by its client id")]
    Revoke {
        #[arg(
            value_name = "CLIENT_ID",
            help = "Client id from `orbiscreen pair list`"
        )]
        client_id: String,
    },
}

#[derive(Subcommand, Debug)]
enum DisplayAction {
    #[command(about = "Show current virtual display properties")]
    Show,
    #[command(about = "Set virtual display resolution and refresh rate (e.g. 1920x1080@60)")]
    Set {
        #[arg(
            value_name = "SPEC",
            help = "Resolution spec (e.g. 1920x1080@60 or 2560x1440@120)"
        )]
        spec: Option<String>,
        #[arg(long, help = "Display width in pixels")]
        width: Option<u32>,
        #[arg(long, help = "Display height in pixels")]
        height: Option<u32>,
        #[arg(long, help = "Refresh rate in Hz")]
        fps: Option<u32>,
    },
}

#[derive(Subcommand, Debug)]
enum ProfileAction {
    #[command(about = "List saved display profiles")]
    List {
        #[arg(long, help = "Output profile information in JSON format")]
        json: bool,
    },
    #[command(about = "Apply a saved profile to an active display session")]
    Apply {
        #[arg(value_name = "PROFILE", help = "Profile id or name, or 'default'")]
        profile: String,
        #[arg(
            long,
            help = "Active session id or device key (optional when one session is active)"
        )]
        session: Option<String>,
    },
    #[command(about = "Save the current layout of the active virtual display as a profile")]
    Save {
        #[arg(value_name = "NAME", help = "New profile name")]
        name: String,
        #[arg(long, help = "Active session id or device key")]
        session: Option<String>,
        #[arg(
            long,
            help = "Do not apply this profile automatically for the current monitor layout"
        )]
        no_auto: bool,
    },
    #[command(about = "Create a mirror profile replicating a physical monitor")]
    Mirror {
        #[arg(value_name = "NAME", help = "New profile name")]
        name: String,
        #[arg(
            long,
            default_value = "primary",
            help = "Source monitor: primary, output name or UUID"
        )]
        source: String,
        #[arg(long, help = "Device key the profile belongs to")]
        device: Option<String>,
        #[arg(
            long,
            help = "Do not apply this profile automatically for the current monitor layout"
        )]
        no_auto: bool,
    },
    #[command(about = "Delete a saved profile")]
    Delete {
        #[arg(value_name = "PROFILE", help = "Profile id or name")]
        profile: String,
    },
    #[command(about = "Rename a saved profile")]
    Rename {
        #[arg(value_name = "PROFILE", help = "Profile id or name")]
        profile: String,
        #[arg(value_name = "NAME", help = "New profile name")]
        name: String,
    },
}

#[derive(Subcommand, Debug)]
enum ServiceAction {
    #[command(about = "Show status of systemd user service")]
    Status,
    #[command(about = "Start daemon in background as systemd service")]
    Start,
    #[command(about = "Stop background systemd service")]
    Stop,
    #[command(about = "Restart background systemd service")]
    Restart,
    #[command(about = "Enable systemd service to start at login")]
    Enable,
    #[command(about = "Disable systemd service from starting at login")]
    Disable,
    #[command(about = "Install systemd user service file")]
    Install,
    #[command(about = "Cleanly uninstall systemd service and data")]
    Uninstall,
    #[command(about = "View or tail live logs from background service")]
    Logs {
        #[arg(short, long, help = "Follow log output in real time")]
        follow: bool,
        #[arg(
            short = 'n',
            long,
            default_value = "50",
            help = "Number of log lines to show"
        )]
        lines: usize,
    },
}

fn init_tracing(verbose: u8) {
    let level = match verbose {
        0 => Level::INFO,
        1 => Level::DEBUG,
        _ => Level::TRACE,
    };
    let filter_str = format!(
        "{},zbus=error,ashpd=error,wayland_backend=off,evdi::events=error",
        level.as_str()
    );
    let filter = EnvFilter::try_from_default_env().unwrap_or_else(|_| EnvFilter::new(filter_str));
    let _ = tracing_log::LogTracer::init();
    let _ = tracing_subscriber::fmt().with_env_filter(filter).try_init();
}

fn load_or_default_config(path: &Path) -> Result<Config, Box<dyn std::error::Error + Send + Sync>> {
    match std::fs::read_to_string(path) {
        Ok(s) => Ok(load_config(&s)?),
        Err(e) if e.kind() == std::io::ErrorKind::NotFound => Ok(Config::default()),
        Err(e) => Err(e.into()),
    }
}

enum FrameSource {
    Evdi(EvdiFramePump, Arc<orbiscreen_core::frame_pool::FramePool>),
    Capture(CaptureSession),
    WlrVirtual {
        session: CaptureSession,
        output: WlrootsVirtualOutput,
    },
}

impl FrameSource {
    async fn next_outcome(&mut self) -> pipeline::SourceOutcome {
        match self {
            FrameSource::Evdi(pump, pool) => match pump.next_frame().await {
                Some(frame) => pipeline::SourceOutcome::Frame(pipeline::CaptureFrame {
                    width: frame.width,
                    height: frame.height,
                    data: pool.wrap(frame.data),
                }),
                None => pipeline::SourceOutcome::Ended,
            },
            FrameSource::Capture(capture) => match capture.next_frame().await {
                Ok(frame) => pipeline::SourceOutcome::Frame(pipeline::CaptureFrame {
                    width: frame.width,
                    height: frame.height,
                    data: frame.data,
                }),
                Err(orbiscreen_capture::CaptureError::Parked) => pipeline::SourceOutcome::Parked,
                Err(e) => pipeline::SourceOutcome::Retryable(e.to_string()),
            },
            FrameSource::WlrVirtual { session, .. } => match session.next_frame().await {
                Ok(frame) => pipeline::SourceOutcome::Frame(pipeline::CaptureFrame {
                    width: frame.width,
                    height: frame.height,
                    data: frame.data,
                }),
                Err(orbiscreen_capture::CaptureError::Parked) => pipeline::SourceOutcome::Parked,
                Err(e) => pipeline::SourceOutcome::Retryable(e.to_string()),
            },
        }
    }

    fn backend_name(&self) -> &'static str {
        match self {
            FrameSource::Evdi(_, _) => orbiscreen_core::backend::BackendId::Evdi.as_str(),
            FrameSource::WlrVirtual { .. } => {
                orbiscreen_core::backend::BackendId::WlrVirtual.as_str()
            }
            FrameSource::Capture(c) => c.backend().backend_id().as_str(),
        }
    }

    fn is_ended(&self) -> bool {
        match self {
            FrameSource::Evdi(_, _) => false,
            FrameSource::Capture(capture) => capture.is_ended(),
            FrameSource::WlrVirtual { session, .. } => session.is_ended(),
        }
    }

    fn actual_dimensions(&self) -> (u32, u32) {
        match self {
            FrameSource::Evdi(pump, _) => pump.actual_dimensions(),
            FrameSource::Capture(capture) => (capture.width(), capture.height()),
            FrameSource::WlrVirtual { session, .. } => (session.width(), session.height()),
        }
    }

    fn virtual_output_lease(&self) -> orbiscreen_capture::VirtualOutputLease {
        match self {
            FrameSource::Capture(capture)
            | FrameSource::WlrVirtual {
                session: capture, ..
            } => capture.virtual_output_lease(),
            FrameSource::Evdi(_, _) => orbiscreen_capture::VirtualOutputLease::none(),
        }
    }

    async fn virtual_output_name(&self) -> Option<String> {
        match self {
            FrameSource::WlrVirtual { output, .. } => Some(output.name().to_string()),
            FrameSource::Capture(capture) => capture.virtual_output_name().await,
            FrameSource::Evdi(_, _) => None,
        }
    }
}

impl pipeline::CaptureSource for FrameSource {
    fn next_frame(&mut self) -> impl std::future::Future<Output = pipeline::SourceOutcome> + Send {
        self.next_outcome()
    }

    fn is_ended(&self) -> bool {
        FrameSource::is_ended(self)
    }

    fn backend_name(&self) -> &'static str {
        FrameSource::backend_name(self)
    }
}

#[tokio::main]
async fn main() -> ExitCode {
    let cli = Cli::parse();
    if cli.version || matches!(cli.command, Some(Command::Version { .. })) {
        let json = match cli.command {
            Some(Command::Version { json }) => json,
            _ => false,
        };
        ui::print_version_card(json);
        return ExitCode::SUCCESS;
    }
    init_tracing(cli.verbose);

    let config_path = cli
        .config
        .clone()
        .unwrap_or_else(orbiscreen_core::default_config_path);
    let mut cfg = match load_or_default_config(&config_path) {
        Ok(c) => c,
        Err(e) => {
            eprintln!("config error: {e}");
            return ExitCode::from(2);
        }
    };

    match cli.command {
        Some(Command::Start {
            no_mdns,
            daemon,
            width,
            height,
            fps,
        }) => {
            let explicit_size = width.is_some() || height.is_some() || fps.is_some();
            if let Some(w) = width {
                cfg.display.width = w;
            }
            if let Some(h) = height {
                cfg.display.height = h;
            }
            if let Some(f) = fps {
                cfg.display.refresh_rate_hz = f;
            }
            if daemon {
                if explicit_size {
                    eprintln!(
                        "{} --width/--height/--fps are ignored with --daemon, which only hands over to systemd.",
                        ui::badge_warn()
                    );
                    eprintln!("   Use 'orbiscreen display set {}x{}@{}' to change the service's display size.",
                        cfg.display.width, cfg.display.height, cfg.display.refresh_rate_hz);
                }
                run_service_action(ServiceAction::Start).await
            } else {
                if is_daemon_already_running(cfg.transport.signaling_port).await {
                    ui::print_banner();
                    println!();
                    println!(
                        "{} Orbiscreen is already running in the background",
                        ui::badge_warn()
                    );
                    println!(
                        "   Run 'orbiscreen status' to view live status, or 'orbiscreen stop' to stop it.\n"
                    );
                    return ExitCode::SUCCESS;
                }
                if explicit_size {
                    ui::print_banner();
                    println!();
                    println!(
                        "{} Starting at {}x{} @ {} Hz (this run only)",
                        ui::badge_info(),
                        cfg.display.width,
                        cfg.display.height,
                        cfg.display.refresh_rate_hz
                    );
                    println!(
                        "   Persist it with: orbiscreen display set {}x{}@{}\n",
                        cfg.display.width, cfg.display.height, cfg.display.refresh_rate_hz
                    );
                }
                match run_start(cfg, no_mdns).await {
                    Ok(()) => {
                        cleanup_lingering_audio_sinks();
                        ExitCode::SUCCESS
                    }
                    Err(e) => {
                        let err_str = e.to_string();
                        if err_str.contains("Address already in use") {
                            ui::print_banner();
                            println!();
                            println!(
                                "{} Orbiscreen is already running in the background (port in use)",
                                ui::badge_warn()
                            );
                            println!(
                                "   Run 'orbiscreen status' to view live status, or 'orbiscreen stop' to stop it.\n"
                            );
                        } else {
                            error!("orbiscreen start failed: {e}");
                        }
                        ExitCode::from(1)
                    }
                }
            }
        }
        Some(Command::Stop) => {
            cleanup_lingering_audio_sinks();
            match dbus::request_stop().await {
                Ok(reply) => {
                    ui::print_stop_card(false, &reply);
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    let systemd_status = std::process::Command::new("systemctl")
                        .args(["--user", "is-active", "orbiscreen"])
                        .output()
                        .ok()
                        .map(|o| String::from_utf8_lossy(&o.stdout).trim().to_string())
                        .unwrap_or_default();
                    if systemd_status == "active" {
                        run_service_action(ServiceAction::Stop).await
                    } else if kill_lingering_orbiscreen_processes() {
                        ui::print_stop_card(false, "Terminated lingering daemon process");
                        ExitCode::SUCCESS
                    } else {
                        let err_str = e.to_string();
                        if err_str.contains("No such file or directory")
                            || err_str.contains("ServiceUnknown")
                            || err_str.contains("NameHasNoOwner")
                        {
                            ui::print_stop_card(false, "Daemon is not running on the session bus");
                        } else {
                            ui::print_stop_card(false, &format!("Stop failed: {e}"));
                        }
                        ExitCode::from(1)
                    }
                }
            }
        }
        Some(Command::Status { json }) => run_status(json, cfg.transport.signaling_port).await,
        Some(Command::Display { action }) => run_display(&config_path, action).await,
        Some(Command::Devices { json }) => run_devices(json).await,
        Some(Command::Pair { action }) => run_pair(action).await,
        Some(Command::Profile { action }) => run_profile(action).await,
        Some(Command::Doctor { json, fix, yes }) => {
            if fix {
                run_doctor_fix(yes).await
            } else {
                run_doctor(json).await
            }
        }
        Some(Command::Service { action }) => run_service_action(action).await,
        Some(Command::Gui) => {
            let exe_path = std::env::current_exe()
                .ok()
                .and_then(|p| p.parent().map(|d| d.join("orbiscreen-gui")));
            let target = if let Some(ref p) = exe_path {
                if p.exists() {
                    p.as_path()
                } else {
                    std::path::Path::new("orbiscreen-gui")
                }
            } else {
                std::path::Path::new("orbiscreen-gui")
            };
            let mut cmd = std::process::Command::new(target);
            if let Some(home) = std::env::var_os("HOME") {
                let legacy_path = std::path::PathBuf::from(home)
                    .join(".local/share/applications/orbiscreen.desktop");
                if legacy_path.exists() {
                    if let Ok(content) = std::fs::read_to_string(&legacy_path) {
                        if content.contains("Exec=orbiscreen start") {
                            let _ = std::fs::remove_file(&legacy_path);
                        }
                    }
                }
            }
            match cmd.spawn() {
                Ok(_) => ExitCode::SUCCESS,
                Err(e) => {
                    eprintln!(
                        "Failed to launch Orbiscreen GUI ({}): {}",
                        target.display(),
                        e
                    );
                    ExitCode::FAILURE
                }
            }
        }
        Some(Command::Version { json }) => {
            ui::print_version_card(json);
            if !json {
                if let Some(notice) = update::notice() {
                    println!();
                    println!("{notice}");
                }
            }
            ExitCode::SUCCESS
        }
        Some(Command::Update { json }) => run_update_check(json).await,
        None => match dbus::request_status().await {
            Ok(_) => run_status(false, cfg.transport.signaling_port).await,
            Err(_) => {
                if is_daemon_already_running(cfg.transport.signaling_port).await {
                    run_status(false, cfg.transport.signaling_port).await
                } else {
                    ui::print_banner();
                    ui::print_welcome_card();
                    println!();
                    ExitCode::SUCCESS
                }
            }
        },
    }
}

async fn run_update_check(json: bool) -> ExitCode {
    let current = env!("CARGO_PKG_VERSION");
    let latest = update::latest();
    match latest {
        Some((tag, url)) => {
            let newer = update::is_newer(current, &tag);
            if json {
                println!(
                    "{}",
                    serde_json::json!({
                        "current": current,
                        "latest": tag,
                        "update_available": newer,
                        "url": url,
                    })
                );
            } else if newer {
                println!("A newer Orbiscreen is available: {tag} (installed: v{current})");
                println!("Download: {url}");
            } else {
                println!("Orbiscreen v{current} is up to date.");
            }
            ExitCode::SUCCESS
        }
        None => {
            if json {
                println!(
                    "{}",
                    serde_json::json!({
                        "current": current,
                        "latest": null,
                        "update_available": false,
                        "error": "update check unavailable",
                    })
                );
            } else {
                eprintln!("Could not check for updates (offline or rate limited).");
            }
            ExitCode::SUCCESS
        }
    }
}

async fn query_local_endpoint(port: u16, path: &str) -> Option<serde_json::Value> {
    use tokio::io::{AsyncReadExt, AsyncWriteExt};
    let mut stream = tokio::time::timeout(
        std::time::Duration::from_millis(400),
        tokio::net::TcpStream::connect(("127.0.0.1", port)),
    )
    .await
    .ok()?
    .ok()?;

    let req = format!("GET {path} HTTP/1.1\r\nHost: 127.0.0.1:{port}\r\nConnection: close\r\n\r\n");
    stream.write_all(req.as_bytes()).await.ok()?;

    let mut buf = Vec::with_capacity(1024);
    tokio::time::timeout(
        std::time::Duration::from_millis(400),
        stream.read_to_end(&mut buf),
    )
    .await
    .ok()?
    .ok()?;

    let resp = String::from_utf8_lossy(&buf);
    let body = resp.split("\r\n\r\n").nth(1)?;
    serde_json::from_str(body).ok()
}

async fn is_daemon_already_running(port: u16) -> bool {
    if dbus::request_status().await.is_ok() {
        return true;
    }
    if query_local_endpoint(port, "/health").await.is_some() {
        return true;
    }
    if std::net::TcpListener::bind(("0.0.0.0", port)).is_err() {
        return true;
    }
    false
}

async fn run_status(json: bool, port: u16) -> ExitCode {
    match dbus::request_status().await {
        Ok(reply) => {
            if json {
                println!("{reply}");
                return ExitCode::SUCCESS;
            }
            if let Ok(val) = serde_json::from_str::<serde_json::Value>(&reply) {
                let is_running = val
                    .get("running")
                    .and_then(|v| v.as_bool())
                    .unwrap_or(false);
                let encoder = val
                    .get("encoder")
                    .and_then(|v| v.as_str())
                    .unwrap_or("auto");
                let capture = val
                    .get("capture_backend")
                    .and_then(|v| v.as_str())
                    .unwrap_or("Unknown");
                let active = val
                    .get("active_clients")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(0);
                let usb = val.get("usb_devices").and_then(|v| v.as_u64()).unwrap_or(0);
                let w = val
                    .get("display_width")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(1920);
                let h = val
                    .get("display_height")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(1080);
                let fps = val
                    .get("display_fps")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(60);
                let port = val
                    .get("signaling_port")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(u64::from(port)) as u16;

                let token = read_active_token();

                ui::print_banner();
                ui::print_status_dashboard(
                    is_running, w, h, fps, encoder, capture, port, active, usb, &token,
                );
                ExitCode::SUCCESS
            } else {
                println!("{reply}");
                ExitCode::SUCCESS
            }
        }
        Err(e) => {
            if let Some(health) = query_local_endpoint(port, "/health").await {
                let info = query_local_endpoint(port, "/api/info")
                    .await
                    .unwrap_or_default();
                let is_running = health.get("status").and_then(|v| v.as_str()) == Some("ok");
                let encoder = health
                    .get("encoder")
                    .and_then(|v| v.as_str())
                    .or_else(|| info.get("encoder").and_then(|v| v.as_str()))
                    .unwrap_or("auto");
                let active = health
                    .get("active_clients")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(0);
                let usb = health
                    .get("usb_devices")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(0);
                let w = info
                    .get("display_width")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(1920);
                let h = info
                    .get("display_height")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(1080);
                let fps = info
                    .get("refresh_hz")
                    .and_then(|v| v.as_u64())
                    .unwrap_or(60);
                let capture = "Virtual";
                let token = read_active_token();

                if json {
                    println!(
                        "{}",
                        serde_json::json!({
                            "running": is_running,
                            "encoder": encoder,
                            "capture_backend": capture,
                            "active_clients": active,
                            "usb_devices": usb,
                            "display_width": w,
                            "display_height": h,
                            "display_fps": fps,
                            "signaling_port": port,
                        })
                    );
                    return ExitCode::SUCCESS;
                }

                ui::print_banner();
                ui::print_status_dashboard(
                    is_running, w, h, fps, encoder, capture, port, active, usb, &token,
                );
                return ExitCode::SUCCESS;
            }

            let systemd_status = std::process::Command::new("systemctl")
                .args(["--user", "is-active", "orbiscreen"])
                .output()
                .ok()
                .map(|o| String::from_utf8_lossy(&o.stdout).trim().to_string())
                .unwrap_or_else(|| "inactive".to_string());

            if json {
                println!(
                    "{}",
                    serde_json::json!({
                        "running": false,
                        "systemd_service": systemd_status,
                        "error": e.to_string()
                    })
                );
                return ExitCode::from(1);
            }

            ui::print_banner();
            println!();
            println!(
                "{} {}Orbiscreen Daemon is STOPPED{}",
                ui::badge_err(),
                if ui::colors_enabled() {
                    ui::colors::BOLD
                } else {
                    ""
                },
                if ui::colors_enabled() {
                    ui::colors::RESET
                } else {
                    ""
                }
            );
            println!();
            let rows = vec![
                (
                    "Daemon Process",
                    "Not running (No org.shadow-x78.Orbiscreen on D-Bus)".to_string(),
                ),
                (
                    "Systemd Service",
                    format!("orbiscreen.service ({systemd_status})"),
                ),
                (
                    "Start Foreground",
                    "orbiscreen start (or: orbiscreen up)".to_string(),
                ),
                (
                    "Start Background",
                    "orbiscreen start -d (or: orbiscreen service start)".to_string(),
                ),
                ("Health Check", "orbiscreen doctor".to_string()),
            ];
            ui::print_card("Orbiscreen Daemon Status", &rows);
            println!();
            ExitCode::from(1)
        }
    }
}

async fn run_display(config_path: &Path, action: Option<DisplayAction>) -> ExitCode {
    match action {
        None | Some(DisplayAction::Show) => {
            ui::print_banner();
            println!();
            match load_or_default_config(config_path) {
                Ok(cfg) => {
                    let caps = Capabilities::from_env();
                    let chain = caps.auto_chain();
                    let display_backend = if caps.compositor
                        == orbiscreen_core::session::Compositor::Kde
                        || chain.iter().any(|s| matches!(s, CaptureStep::KwinVirtual))
                    {
                        "KWin Virtual (Native)".to_string()
                    } else if orbiscreen_capture::wlr_virtual_output::detect_ipc_kind().is_some() {
                        "wlroots (Native)".to_string()
                    } else {
                        format!("{:?}", orbiscreen_display::probe())
                    };
                    let rows = vec![
                        (
                            "Resolution",
                            format!("{}x{}", cfg.display.width, cfg.display.height),
                        ),
                        (
                            "Refresh Rate",
                            format!("{} Hz", cfg.display.refresh_rate_hz),
                        ),
                        (
                            "Auto-Orientation",
                            "Supported (Swaps W/H dynamically)".to_string(),
                        ),
                        ("Capture Preferred", cfg.capture.preferred.clone()),
                        ("Display Backend", display_backend),
                    ];
                    ui::print_card("Virtual Display Specification", &rows);
                    println!();
                    println!(
                        "{} {}To change resolution:{} orbiscreen display set <WIDTHxHEIGHT@FPS>",
                        ui::badge_info(),
                        if ui::colors_enabled() {
                            ui::colors::BOLD
                        } else {
                            ""
                        },
                        if ui::colors_enabled() {
                            ui::colors::RESET
                        } else {
                            ""
                        }
                    );
                    println!();
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    eprintln!("{} Config error: {e}", ui::badge_err());
                    ExitCode::from(1)
                }
            }
        }
        Some(DisplayAction::Set {
            spec,
            width,
            height,
            fps,
        }) => {
            let mut cfg = load_or_default_config(config_path).unwrap_or_default();
            let mut parsed_w = width;
            let mut parsed_h = height;
            let mut parsed_fps = fps;

            if let Some(s) = spec {
                let s = s.trim();
                let (res_part, rate_part) = match s.split_once('@') {
                    Some((res, r)) => (res, Some(r)),
                    None => (s, None),
                };
                if let Some((w_str, h_str)) = res_part.split_once('x') {
                    if let Ok(w) = w_str.parse::<u32>() {
                        parsed_w = Some(w);
                    }
                    if let Ok(h) = h_str.parse::<u32>() {
                        parsed_h = Some(h);
                    }
                }
                if let Some(r_str) = rate_part {
                    if let Ok(r) = r_str
                        .trim_end_matches("Hz")
                        .trim_end_matches("hz")
                        .parse::<u32>()
                    {
                        parsed_fps = Some(r);
                    }
                }
            }

            if let Some(w) = parsed_w {
                cfg.display.width = w;
            }
            if let Some(h) = parsed_h {
                cfg.display.height = h;
            }
            if let Some(f) = parsed_fps {
                cfg.display.refresh_rate_hz = f;
            }

            match dump_config(&cfg) {
                Ok(content) => {
                    if let Some(parent) = config_path.parent() {
                        let _ = std::fs::create_dir_all(parent);
                    }
                    if let Err(e) = std::fs::write(config_path, content) {
                        eprintln!("{} Failed to save config: {e}", ui::badge_err());
                        return ExitCode::from(1);
                    }
                    println!(
                        "{} Virtual display set to {}x{} @ {} Hz (saved to {})",
                        ui::badge_ok(),
                        cfg.display.width,
                        cfg.display.height,
                        cfg.display.refresh_rate_hz,
                        config_path.display()
                    );
                    match zbus::Connection::session().await {
                        Ok(conn) => match dbus::call_set_resolution(
                            &conn,
                            cfg.display.width,
                            cfg.display.height,
                            cfg.display.refresh_rate_hz,
                        )
                        .await
                        {
                            Ok(msg) => println!("{} {msg}", ui::badge_ok()),
                            Err(e) => {
                                eprintln!(
                                    "{} Saved, but the running daemon rejected the change: {e}",
                                    ui::badge_warn()
                                );
                                eprintln!(
                                    "   The new size takes effect the next time Orbiscreen starts."
                                );
                            }
                        },
                        Err(e) => {
                            eprintln!(
                                "{} Saved, but no session bus was available: {e}",
                                ui::badge_warn()
                            );
                            eprintln!(
                                "   The new size takes effect the next time Orbiscreen starts."
                            );
                        }
                    }
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    eprintln!("{} Failed to serialize config: {e}", ui::badge_err());
                    ExitCode::from(1)
                }
            }
        }
    }
}

async fn run_devices(json: bool) -> ExitCode {
    let report = tokio::task::spawn_blocking(usb_doctor_report)
        .await
        .unwrap_or_default();

    if json {
        println!(
            "{}",
            serde_json::json!({
                "devices": report.devices,
                "aoa_ready": report.aoa_ready,
                "permission_denied": report.permission_denied,
            })
        );
        return ExitCode::SUCCESS;
    }

    ui::print_banner();
    println!();
    let dev_str = if report.devices.is_empty() {
        format!("{} No devices connected (Hot-plug ready)", ui::badge_ok())
    } else {
        format!(
            "{} {} device(s) connected ({})",
            ui::badge_ok(),
            report.devices.len(),
            report.devices.join(", ")
        )
    };

    let usb_status_str = if report.aoa_ready {
        format!("{} Active (Ready for streaming)", ui::badge_ok())
    } else if report.permission_denied {
        format!(
            "{} Permission denied (Udev rule required)",
            ui::badge_warn()
        )
    } else if !report.devices.is_empty() {
        format!("{} Ready (Auto-connects on stream start)", ui::badge_ok())
    } else {
        format!(
            "{} Hot-plug ready (Plug in Android via USB cable)",
            ui::badge_info()
        )
    };

    let rows = vec![
        ("USB Devices", dev_str),
        ("USB Direct (AOA)", usb_status_str),
        (
            "Auto-Discovery",
            "Active via mDNS on local subnet".to_string(),
        ),
        (
            "Connection Tip",
            "Plug in Android tablet via USB cable for direct low-latency streaming".to_string(),
        ),
    ];
    ui::print_card("Connected Devices & Clients", &rows);
    if report.permission_denied {
        println!();
        println!(
            "  {} To enable direct USB cable streaming for regular users without root:",
            ui::badge_info()
        );
        println!("     1. Run: orbiscreen doctor --fix");
        println!("        (or run: sudo cp data/99-orbiscreen-usb.rules /etc/udev/rules.d/ && sudo udevadm control --reload-rules && sudo udevadm trigger)");
        println!("     2. Or enable 'USB Tethering' on Android for 100% root-free streaming without any udev rules.");
    }
    println!();
    ExitCode::SUCCESS
}

async fn run_service_action(action: ServiceAction) -> ExitCode {
    match action {
        ServiceAction::Status => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "status", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => ExitCode::SUCCESS,
                _ => ExitCode::from(1),
            }
        }
        ServiceAction::Start => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "start", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => {
                    println!("{} Orbiscreen background service started", ui::badge_ok());
                    println!(
                        "{} Run 'orbiscreen status' to view live dashboard",
                        ui::badge_info()
                    );
                    ExitCode::SUCCESS
                }
                _ => {
                    eprintln!(
                        "{} Failed to start orbiscreen.service via systemctl",
                        ui::badge_err()
                    );
                    ExitCode::from(1)
                }
            }
        }
        ServiceAction::Stop => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "stop", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => {
                    println!("{} Orbiscreen background service stopped", ui::badge_ok());
                    ExitCode::SUCCESS
                }
                _ => {
                    eprintln!(
                        "{} Failed to stop orbiscreen.service via systemctl",
                        ui::badge_err()
                    );
                    ExitCode::from(1)
                }
            }
        }
        ServiceAction::Restart => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "restart", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => {
                    println!("{} Orbiscreen background service restarted", ui::badge_ok());
                    ExitCode::SUCCESS
                }
                _ => {
                    eprintln!(
                        "{} Failed to restart orbiscreen.service via systemctl",
                        ui::badge_err()
                    );
                    ExitCode::from(1)
                }
            }
        }
        ServiceAction::Enable => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "enable", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => {
                    println!(
                        "{} Orbiscreen background service enabled at login",
                        ui::badge_ok()
                    );
                    ExitCode::SUCCESS
                }
                _ => {
                    eprintln!("{} Failed to enable orbiscreen.service", ui::badge_err());
                    ExitCode::from(1)
                }
            }
        }
        ServiceAction::Disable => {
            let status = std::process::Command::new("systemctl")
                .args(["--user", "disable", "orbiscreen"])
                .status();
            match status {
                Ok(s) if s.success() => {
                    println!(
                        "{} Orbiscreen background service disabled from login",
                        ui::badge_ok()
                    );
                    ExitCode::SUCCESS
                }
                _ => {
                    eprintln!("{} Failed to disable orbiscreen.service", ui::badge_err());
                    ExitCode::from(1)
                }
            }
        }
        ServiceAction::Install => {
            let unit_dir = if let Some(xdg) = std::env::var_os("XDG_CONFIG_HOME")
                .filter(|v| !v.is_empty() && Path::new(v).is_absolute())
            {
                PathBuf::from(xdg).join("systemd/user")
            } else if let Some(home) = std::env::var_os("HOME").filter(|v| !v.is_empty()) {
                PathBuf::from(home).join(".config/systemd/user")
            } else {
                PathBuf::from(".config/systemd/user")
            };
            let _ = std::fs::create_dir_all(&unit_dir);
            let unit_path = unit_dir.join("orbiscreen.service");
            let unit_content = r#"[Unit]
Description=Orbiscreen Virtual Display Daemon
After=graphical-session.target
PartOf=graphical-session.target

[Service]
ExecStart=/usr/bin/orbiscreen start
Restart=on-failure
RestartSec=2s

[Install]
WantedBy=graphical-session.target
"#;
            if let Err(e) = std::fs::write(&unit_path, unit_content) {
                eprintln!("{} Failed to write unit file: {e}", ui::badge_err());
                return ExitCode::from(1);
            }
            let _ = std::process::Command::new("systemctl")
                .args(["--user", "daemon-reload"])
                .status();
            println!(
                "{} Installed systemd user service to {}",
                ui::badge_ok(),
                unit_path.display()
            );
            ExitCode::SUCCESS
        }
        ServiceAction::Uninstall => tokio::task::spawn_blocking(run_uninstall)
            .await
            .unwrap_or(ExitCode::from(1)),
        ServiceAction::Logs { follow, lines } => {
            let mut cmd = std::process::Command::new("journalctl");
            cmd.args(["--user", "-u", "orbiscreen", "-n", &lines.to_string()]);
            if follow {
                cmd.arg("-f");
            }
            let status = cmd.status();
            match status {
                Ok(s) if s.success() => ExitCode::SUCCESS,
                _ => ExitCode::from(1),
            }
        }
    }
}

fn run_uninstall() -> ExitCode {
    println!("[Orbiscreen] Uninstalling...");
    let mut failures = 0u32;

    for (program, args) in [
        ("systemctl", ["--user", "stop", "orbiscreen"].as_slice()),
        ("systemctl", ["--user", "disable", "orbiscreen"].as_slice()),
        ("systemctl", ["--user", "daemon-reload"].as_slice()),
    ] {
        match std::process::Command::new(program).args(args).status() {
            Ok(status) if status.success() => {}
            Ok(status) => {
                warn!("{program} {args:?} exited with {status} (may be already removed)");
            }
            Err(e) => {
                warn!("failed to run {program}: {e}");
            }
        }
    }

    let remove_file = |path: &Path, failures: &mut u32| match std::fs::remove_file(path) {
        Ok(()) => {}
        Err(e) if e.kind() == std::io::ErrorKind::NotFound => {}
        Err(e) => {
            warn!("failed to remove {}: {e}", path.display());
            *failures += 1;
        }
    };
    let remove_dir = |path: &Path, failures: &mut u32| match std::fs::remove_dir_all(path) {
        Ok(()) => {}
        Err(e) if e.kind() == std::io::ErrorKind::NotFound => {}
        Err(e) => {
            warn!("failed to remove {}: {e}", path.display());
            *failures += 1;
        }
    };

    match std::env::var_os("HOME").map(PathBuf::from) {
        Some(home) if home.is_absolute() => {
            remove_file(&home.join(".local/bin/orbiscreen"), &mut failures);
            remove_file(
                &home.join(".config/systemd/user/orbiscreen.service"),
                &mut failures,
            );
            remove_dir(&home.join(".local/share/orbiscreen"), &mut failures);
        }
        _ => warn!("HOME is not set or not absolute; skipping user-level removal"),
    }

    remove_file(Path::new("/usr/bin/orbiscreen"), &mut failures);
    remove_file(Path::new("/usr/bin/orbiscreen-gui"), &mut failures);
    remove_file(
        Path::new("/usr/share/applications/orbiscreen.desktop"),
        &mut failures,
    );
    remove_dir(Path::new("/usr/share/orbiscreen"), &mut failures);

    if failures == 0 {
        println!("[Orbiscreen] Uninstallation complete.");
        ExitCode::SUCCESS
    } else {
        println!(
            "[Orbiscreen] Uninstallation finished with {failures} error(s); see warnings above."
        );
        ExitCode::from(1)
    }
}

fn read_active_token() -> String {
    match std::fs::read_to_string(orbiscreen_core::default_token_path()) {
        Ok(raw) => raw.trim().to_string(),
        Err(e) => {
            warn!(
                "session token unavailable ({}); run `orbiscreen token` to mint a new one",
                e
            );
            String::new()
        }
    }
}

type DynError = Box<dyn std::error::Error + Send + Sync>;

fn gop_on_demand_from_env() -> bool {
    std::env::var("ORBISCREEN_INFINITE_GOP")
        .map(|v| matches!(v.trim(), "1" | "true" | "yes"))
        .unwrap_or(false)
}

fn uses_per_client_kwin(preference: CapturePreference, caps: &Capabilities) -> bool {
    match preference {
        CapturePreference::KwinVirtual => true,
        CapturePreference::Auto => caps.is_kde_wayland(),
        _ => false,
    }
}

fn resolve_client_dir() -> PathBuf {
    std::env::var_os("ORBISCREEN_CLIENT_DIR")
        .map(PathBuf::from)
        .filter(|p| p.exists())
        .or_else(|| {
            if std::env::var_os("ORBISCREEN_CLIENT_DIR").is_some() {
                warn!("ORBISCREEN_CLIENT_DIR does not exist; falling back to defaults");
            }
            let mut paths = vec![
                std::env::current_dir()
                    .unwrap_or_default()
                    .join("clients")
                    .join("web"),
                PathBuf::from("/usr/share/orbiscreen/client"),
                PathBuf::from("/app/share/orbiscreen/client"),
            ];
            if let Ok(home) = std::env::var("HOME") {
                paths.insert(
                    1,
                    PathBuf::from(home).join(".local/share/orbiscreen/client"),
                );
            }
            paths.into_iter().find(|p| p.exists())
        })
        .unwrap_or_else(|| PathBuf::from("clients/web"))
}

fn secure_token_permissions(token_path: &std::path::Path) {
    #[cfg(unix)]
    {
        use std::os::unix::fs::PermissionsExt as _;
        if let Some(parent) = token_path.parent() {
            if let Err(e) = std::fs::create_dir_all(parent) {
                eprintln!("could not create {}: {e}", parent.display());
            }
            if let Err(e) = std::fs::set_permissions(parent, std::fs::Permissions::from_mode(0o700))
            {
                eprintln!(
                    "could not restrict permissions on {}: {e}",
                    parent.display()
                );
            }
        }
        if token_path.exists() {
            if let Err(e) =
                std::fs::set_permissions(token_path, std::fs::Permissions::from_mode(0o600))
            {
                eprintln!(
                    "could not restrict permissions on {}: {e}",
                    token_path.display()
                );
            }
        }
    }
    #[cfg(not(unix))]
    let _ = token_path;
}

fn load_or_create_token() -> String {
    let token_path = orbiscreen_core::default_token_path();
    if let Ok(existing) = std::fs::read_to_string(&token_path) {
        let existing = existing.trim().to_string();
        if existing.len() >= 32 {
            secure_token_permissions(&token_path);
            return existing;
        }
    }
    let t = orbiscreen_transport::generate_token();
    secure_token_permissions(&token_path);
    let write_result = {
        #[cfg(unix)]
        {
            use std::io::Write as _;
            use std::os::unix::fs::{OpenOptionsExt as _, PermissionsExt as _};
            std::fs::OpenOptions::new()
                .create(true)
                .write(true)
                .truncate(true)
                .mode(0o600)
                .open(&token_path)
                .and_then(|mut file| {
                    file.set_permissions(std::fs::Permissions::from_mode(0o600))?;
                    file.write_all(t.as_bytes())
                })
        }
        #[cfg(not(unix))]
        {
            std::fs::write(&token_path, &t)
        }
    };
    if let Err(e) = write_result {
        eprintln!(
            "could not persist the session token to {}: {e}",
            token_path.display()
        );
    }
    secure_token_permissions(&token_path);
    t
}

async fn run_pair(action: Option<PairAction>) -> ExitCode {
    let action = action.unwrap_or(PairAction::List);
    let conn = match async {
        let builder = zbus::connection::Builder::session();
        builder.build().await
    }
    .await
    {
        Ok(conn) => conn,
        Err(e) => {
            eprintln!("{} Cannot reach the session bus: {e}", ui::badge_warn());
            return ExitCode::from(1);
        }
    };
    match action {
        PairAction::List => match dbus::call_pair_list(&conn).await {
            Ok(json) => {
                print_pair_list(&json);
                ExitCode::SUCCESS
            }
            Err(e) => print_pair_unreachable(e),
        },
        PairAction::Approve { id } => {
            let id = id.unwrap_or_default();
            match dbus::call_pair_approve(&conn, &id).await {
                Ok(json) => print_pair_outcome(
                    &json,
                    "Pairing approved. The device picks up its credential automatically.",
                ),
                Err(e) => print_pair_unreachable(e),
            }
        }
        PairAction::Deny { id } => {
            let id = id.unwrap_or_default();
            match dbus::call_pair_deny(&conn, &id).await {
                Ok(json) => print_pair_outcome(&json, "Pairing request denied."),
                Err(e) => print_pair_unreachable(e),
            }
        }
        PairAction::Revoke { client_id } => match dbus::call_pair_revoke(&conn, &client_id).await {
            Ok(json) => print_pair_outcome(&json, "Paired device revoked."),
            Err(e) => print_pair_unreachable(e),
        },
    }
}

fn print_profile_failure(json: &str) -> ExitCode {
    match serde_json::from_str::<serde_json::Value>(json) {
        Ok(value) => {
            let error = value["error"]
                .as_str()
                .unwrap_or("profile operation failed");
            println!("{} {error}", ui::badge_warn());
        }
        Err(_) => println!("{} Unexpected daemon reply: {json}", ui::badge_warn()),
    }
    ExitCode::from(1)
}

async fn run_profile(action: Option<ProfileAction>) -> ExitCode {
    let action = action.unwrap_or(ProfileAction::List { json: false });
    let conn = match zbus::connection::Builder::session().build().await {
        Ok(conn) => conn,
        Err(e) => {
            eprintln!("{} Cannot reach the session bus: {e}", ui::badge_warn());
            return ExitCode::from(1);
        }
    };
    match action {
        ProfileAction::List { json } => match dbus::call_profile_list(&conn).await {
            Ok(reply) => {
                if json {
                    println!("{reply}");
                    return ExitCode::SUCCESS;
                }
                let Ok(value) = serde_json::from_str::<serde_json::Value>(&reply) else {
                    println!("{reply}");
                    return ExitCode::SUCCESS;
                };
                if value["ok"] != serde_json::Value::Bool(true) {
                    return print_profile_failure(&reply);
                }
                if value["supported"] != serde_json::Value::Bool(true) {
                    println!(
                        "{} Display profiles require KDE Plasma Wayland per-client displays.",
                        ui::badge_warn()
                    );
                    return ExitCode::from(1);
                }
                let profiles = value["profiles"].as_array().cloned().unwrap_or_default();
                if profiles.is_empty() {
                    println!("{} No display profiles saved.", ui::badge_info());
                    println!("   Save the current layout with: orbiscreen profile save <name>");
                    return ExitCode::SUCCESS;
                }
                let active = value["active"].as_array().cloned().unwrap_or_default();
                println!("{} Display profiles:", ui::badge_info());
                for profile in profiles {
                    let id = profile["id"].as_str().unwrap_or("");
                    let name = profile["name"].as_str().unwrap_or("Profile");
                    let device = profile["device_label"]
                        .as_str()
                        .filter(|label| !label.is_empty())
                        .or_else(|| profile["device_key"].as_str())
                        .unwrap_or("device");
                    let mode = profile["mode"].as_str().unwrap_or("extended");
                    let width = profile["width"].as_u64().unwrap_or(0);
                    let height = profile["height"].as_u64().unwrap_or(0);
                    let refresh = profile["refresh_hz"].as_u64().unwrap_or(60);
                    let auto = profile["auto_apply"].as_bool().unwrap_or(false);
                    let is_active = active
                        .iter()
                        .any(|entry| entry["profile_id"].as_str() == Some(id));
                    println!(
                        "   {} {name} [{id}] — {device} · {mode} · {width}x{height}@{refresh}Hz{} {}",
                        if is_active { "●" } else { "○" },
                        if auto { "· auto" } else { "" },
                        if is_active { "(active)" } else { "" },
                    );
                }
                ExitCode::SUCCESS
            }
            Err(e) => {
                println!("{} Profiles call failed: {e}", ui::badge_warn());
                ExitCode::from(1)
            }
        },
        ProfileAction::Apply { profile, session } => {
            let reply =
                dbus::call_profile_apply(&conn, session.as_deref().unwrap_or(""), &profile).await;
            match reply {
                Ok(reply) => match serde_json::from_str::<serde_json::Value>(&reply) {
                    Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
                        let screen = &value["screen"];
                        println!(
                            "{} Profile applied: {}x{} on {}.",
                            ui::badge_ok(),
                            screen["width"].as_u64().unwrap_or(0),
                            screen["height"].as_u64().unwrap_or(0),
                            screen["connector"].as_str().unwrap_or("display")
                        );
                        ExitCode::SUCCESS
                    }
                    _ => print_profile_failure(&reply),
                },
                Err(e) => {
                    println!("{} Apply profile failed: {e}", ui::badge_warn());
                    ExitCode::from(1)
                }
            }
        }
        ProfileAction::Save {
            name,
            session,
            no_auto,
        } => {
            match dbus::call_profile_save(&conn, session.as_deref().unwrap_or(""), &name, !no_auto)
                .await
            {
                Ok(reply) => match serde_json::from_str::<serde_json::Value>(&reply) {
                    Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
                        let profile = &value["profile"];
                        println!(
                            "{} Saved profile '{}' ({}).",
                            ui::badge_ok(),
                            profile["name"].as_str().unwrap_or(&name),
                            profile["id"].as_str().unwrap_or("")
                        );
                        ExitCode::SUCCESS
                    }
                    _ => print_profile_failure(&reply),
                },
                Err(e) => {
                    println!("{} Save profile failed: {e}", ui::badge_warn());
                    ExitCode::from(1)
                }
            }
        }
        ProfileAction::Mirror {
            name,
            source,
            device,
            no_auto,
        } => {
            let Ok(listing) = dbus::call_profile_list(&conn).await else {
                println!("{} Could not query physical outputs.", ui::badge_warn());
                return ExitCode::from(1);
            };
            let Ok(value) = serde_json::from_str::<serde_json::Value>(&listing) else {
                return print_profile_failure(&listing);
            };
            if value["supported"] != serde_json::Value::Bool(true) {
                println!(
                    "{} Display profiles require KDE Plasma Wayland per-client displays.",
                    ui::badge_warn()
                );
                return ExitCode::from(1);
            }
            let outputs = value["physical_outputs"]
                .as_array()
                .cloned()
                .unwrap_or_default();
            let chosen = if source.eq_ignore_ascii_case("primary") {
                outputs
                    .iter()
                    .find(|o| o["primary"] == serde_json::Value::Bool(true))
            } else {
                outputs.iter().find(|o| {
                    o["name"].as_str() == Some(source.as_str())
                        || o["uuid"].as_str() == Some(source.as_str())
                })
            };
            let Some(chosen) = chosen else {
                println!(
                    "{} Physical output '{source}' was not found.",
                    ui::badge_warn()
                );
                return ExitCode::from(1);
            };
            let output_name = chosen["name"].as_str().unwrap_or("primary").to_string();
            let output_uuid = chosen["uuid"].as_str().map(str::to_string);
            let active = value["active"].as_array().cloned().unwrap_or_default();
            let device_key = match device {
                Some(raw) => {
                    if raw.starts_with("key:")
                        || raw.starts_with("paired:")
                        || raw.starts_with("name:")
                    {
                        raw
                    } else {
                        orbiscreen_core::profiles::normalize_device_key(Some(&raw), None, &raw)
                    }
                }
                None => active
                    .first()
                    .and_then(|entry| entry["device_key"].as_str())
                    .map(str::to_string)
                    .unwrap_or_default(),
            };
            if device_key.is_empty() {
                println!(
                    "{} No active device found; pass --device <client key>.",
                    ui::badge_warn()
                );
                return ExitCode::from(1);
            }
            let width = chosen["width"].as_u64().unwrap_or(1920) as u32;
            let height = chosen["height"].as_u64().unwrap_or(1080) as u32;
            let refresh = chosen["refresh_hz"].as_u64().map(|v| v as u32);
            let draft = orbiscreen_core::profiles::DisplayProfileDraft {
                name,
                device_key,
                device_label: String::new(),
                mode: orbiscreen_core::profiles::ProfileMode::Mirror,
                width: Some(width),
                height: Some(height),
                refresh_hz: refresh,
                scale: None,
                rotation: None,
                placement: None,
                mirror_source: Some(orbiscreen_core::profiles::OutputRef::new(
                    output_name,
                    output_uuid,
                )),
                auto_apply: !no_auto,
                topology_fingerprint: value["topology_fingerprint"].as_str().map(str::to_string),
            };
            let payload = serde_json::to_string(&draft).unwrap_or_default();
            match dbus::call_profile_create(&conn, &payload).await {
                Ok(reply) => match serde_json::from_str::<serde_json::Value>(&reply) {
                    Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
                        let profile = &value["profile"];
                        println!(
                            "{} Created mirror profile '{}' ({}).",
                            ui::badge_ok(),
                            profile["name"].as_str().unwrap_or("profile"),
                            profile["id"].as_str().unwrap_or("")
                        );
                        ExitCode::SUCCESS
                    }
                    _ => print_profile_failure(&reply),
                },
                Err(e) => {
                    println!("{} Create profile failed: {e}", ui::badge_warn());
                    ExitCode::from(1)
                }
            }
        }
        ProfileAction::Delete { profile } => {
            let id = match dbus::call_profile_list(&conn).await {
                Ok(reply) => serde_json::from_str::<serde_json::Value>(&reply)
                    .ok()
                    .and_then(|value| {
                        value["profiles"].as_array().and_then(|profiles| {
                            profiles
                                .iter()
                                .find(|entry| {
                                    entry["id"].as_str() == Some(profile.as_str())
                                        || entry["name"].as_str() == Some(profile.as_str())
                                })
                                .and_then(|entry| entry["id"].as_str())
                                .map(str::to_string)
                        })
                    })
                    .unwrap_or(profile),
                Err(_) => profile,
            };
            match dbus::call_profile_delete(&conn, &id).await {
                Ok(reply) => match serde_json::from_str::<serde_json::Value>(&reply) {
                    Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
                        println!("{} Profile deleted.", ui::badge_ok());
                        ExitCode::SUCCESS
                    }
                    _ => print_profile_failure(&reply),
                },
                Err(e) => {
                    println!("{} Delete profile failed: {e}", ui::badge_warn());
                    ExitCode::from(1)
                }
            }
        }
        ProfileAction::Rename { profile, name } => {
            let Ok(reply) = dbus::call_profile_list(&conn).await else {
                println!("{} Could not list profiles.", ui::badge_warn());
                return ExitCode::from(1);
            };
            let Ok(value) = serde_json::from_str::<serde_json::Value>(&reply) else {
                return print_profile_failure(&reply);
            };
            let Some(mut entry) = value["profiles"].as_array().and_then(|profiles| {
                profiles
                    .iter()
                    .find(|entry| {
                        entry["id"].as_str() == Some(profile.as_str())
                            || entry["name"].as_str() == Some(profile.as_str())
                    })
                    .cloned()
            }) else {
                println!("{} Profile '{profile}' was not found.", ui::badge_warn());
                return ExitCode::from(1);
            };
            entry["name"] = serde_json::Value::String(name);
            let payload = serde_json::to_string(&entry).unwrap_or_default();
            match dbus::call_profile_update(&conn, &payload).await {
                Ok(reply) => match serde_json::from_str::<serde_json::Value>(&reply) {
                    Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
                        println!("{} Profile renamed.", ui::badge_ok());
                        ExitCode::SUCCESS
                    }
                    _ => print_profile_failure(&reply),
                },
                Err(e) => {
                    println!("{} Rename profile failed: {e}", ui::badge_warn());
                    ExitCode::from(1)
                }
            }
        }
    }
}

fn print_pair_unreachable(e: zbus::Error) -> ExitCode {
    let err_str = e.to_string();
    if err_str.contains("ServiceUnknown")
        || err_str.contains("NameHasNoOwner")
        || err_str.contains("No such file or directory")
    {
        println!(
            "{} The Orbiscreen daemon is not running on the session bus.",
            ui::badge_warn()
        );
        println!("   Start it with 'orbiscreen start', then retry 'orbiscreen pair list'.");
    } else {
        println!("{} Pairing call failed: {e}", ui::badge_warn());
    }
    ExitCode::from(1)
}

fn print_pair_outcome(json: &str, success_msg: &str) -> ExitCode {
    match serde_json::from_str::<serde_json::Value>(json) {
        Ok(value) if value["ok"] == serde_json::Value::Bool(true) => {
            println!("{} {success_msg}", ui::badge_ok());
            if let Some(label) = value["label"].as_str() {
                println!("   Device: {label}");
            }
            ExitCode::SUCCESS
        }
        Ok(value) => {
            let reason = value["error"]
                .as_str()
                .unwrap_or("no matching pairing entry");
            println!("{} {reason}", ui::badge_warn());
            println!("   Run 'orbiscreen pair list' to see the pending requests.");
            ExitCode::from(1)
        }
        Err(_) => {
            println!("{} Unexpected daemon reply: {json}", ui::badge_warn());
            ExitCode::from(1)
        }
    }
}

fn print_pair_list(json: &str) {
    let Ok(value) = serde_json::from_str::<serde_json::Value>(json) else {
        println!("{json}");
        return;
    };
    let requests = value["requests"].as_array().cloned().unwrap_or_default();
    let clients = value["clients"].as_array().cloned().unwrap_or_default();
    if requests.is_empty() && clients.is_empty() {
        println!(
            "{} No pending pairing requests and no paired devices.",
            ui::badge_info()
        );
        println!("   A device submits a pairing request from the client app's connect screen.");
        return;
    }
    if !requests.is_empty() {
        let now = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap_or_default()
            .as_secs();
        println!("{} Pending pairing request(s):", ui::badge_info());
        for (i, req) in requests.iter().enumerate() {
            let label = req["label"].as_str().unwrap_or("device");
            let peer = req["peer"].as_str().unwrap_or("?");
            let id = req["request_id"].as_str().unwrap_or("");
            let age = now.saturating_sub(req["created_at"].as_u64().unwrap_or(now));
            println!("   {}. {label} ({peer}), submitted {age}s ago", i + 1);
            println!("      id: {id}");
        }
        println!(
            "   Accept with: orbiscreen pair approve <id>   (or just 'orbiscreen pair approve')"
        );
    }
    if !clients.is_empty() {
        println!("{} Paired device(s):", ui::badge_ok());
        for client in clients.iter() {
            let label = client["label"].as_str().unwrap_or("device");
            let id = client["client_id"].as_str().unwrap_or("?");
            println!("   - {label} (client id: {id})");
        }
        println!("   Revoke with: orbiscreen pair revoke <client id>");
    }
}

async fn run_start_per_client(
    cfg: Config,
    no_mdns: bool,
    gop_on_demand: bool,
) -> Result<(), Box<dyn std::error::Error + Send + Sync>> {
    let is_running = std::sync::Arc::new(std::sync::atomic::AtomicBool::new(true));
    info!(
        "Orbiscreen starting - per-client KWin outputs, encoder preferred = {enc}",
        enc = cfg.encode.preferred_encoder,
    );
    let encode_kind = cfg.encode.preferred_kind();
    let stats = std::sync::Arc::new(Stats::default());
    let encoder_in_use: std::sync::Arc<std::sync::RwLock<Option<&'static str>>> =
        std::sync::Arc::new(std::sync::RwLock::new(None));
    let displays = client_display::spawn_hub(client_display::HubConfig {
        encode_kind,
        bitrate_kbps: cfg.encode.bitrate_kbps,
        gop_on_demand,
        refresh_hz: cfg.display.refresh_rate_hz,
        default_width: cfg.display.width,
        default_height: cfg.display.height,
        stats: std::sync::Arc::clone(&stats),
        encoder_in_use: std::sync::Arc::clone(&encoder_in_use),
        profiles_path: orbiscreen_core::paths::default_profiles_path(),
    });

    let (shutdown_tx, mut shutdown_rx) = tokio::sync::watch::channel(false);
    let shutdown_keepalive = shutdown_tx.clone();
    let pairing = std::sync::Arc::new(
        orbiscreen_transport::pairing::PairingRegistry::load()
            .map_err(|e| format!("pairing registry: {e}"))?,
    );
    let dbus_handles = std::sync::Arc::new(dbus::DaemonHandles {
        owner_uid: dbus::current_uid(),
        is_running: is_running.clone(),
        stats: stats.clone(),
        config: std::sync::RwLock::new(cfg.clone()),
        encoder: "auto",
        encoder_in_use: std::sync::Arc::clone(&encoder_in_use),
        capture_backend: "kwin-virtual",
        shutdown_tx,
        displays: Some(displays.clone()),
        pairing: pairing.clone(),
    });
    tokio::spawn(async move {
        if let Err(e) = dbus::run_dbus_server(dbus_handles).await {
            warn!("D-Bus session service init failed (is D-Bus running?): {e}");
        }
    });
    let (input_tx, _input_rx) = mpsc::channel::<orbiscreen_transport::IncomingInput>(8);
    let (video_tx, video_rx) = mpsc::channel::<H264Packet>(8);
    drop(video_tx);

    let client_dir = resolve_client_dir();
    let host_state = std::sync::Arc::new(orbiscreen_core::host_state::HostActivity::new());
    tokio::spawn(host_state::run(host_state.clone(), shutdown_rx.clone()));
    let transport = Transport::with_token(
        ServerConfig {
            signaling_port: cfg.transport.signaling_port,
            client_web_dir: client_dir,
            enable_usb_supervisors: true,
            output_connector: None,
        },
        input_tx,
        Some(load_or_create_token()),
    )
    .with_pairing(pairing.clone())
    .with_host_state(host_state);
    let token = transport.token().to_owned();
    info!("stream authentication enabled");

    let _mdns = if !no_mdns && cfg.transport.mdns_advertise {
        match orbiscreen_transport::mdns::Advertiser::register(
            &orbiscreen_transport::ServiceDescriptor {
                instance: hostname::get()
                    .ok()
                    .and_then(|h| h.into_string().ok())
                    .unwrap_or_else(|| "orbiscreen-host".into()),
                port: cfg.transport.signaling_port,
            },
        ) {
            Ok(a) => Some(a),
            Err(e) => {
                warn!("mDNS advertise failed (non-fatal): {e}");
                None
            }
        }
    } else {
        None
    };

    ui::print_banner();
    ui::print_startup_card(
        "per-client (created on connect)",
        cfg.encode.preferred_encoder.as_str(),
        "kwin-virtual",
        cfg.transport.signaling_port,
        &token,
        true,
    );

    let mut serve_fut = std::pin::pin!(transport.serve(
        video_rx,
        stats,
        cfg.display.width,
        cfg.display.height,
        cfg.display.refresh_rate_hz,
        "auto",
        shutdown_rx.clone(),
        None,
        Some(displays.clone()),
    ));

    tokio::select! {
        res = &mut serve_fut => {
            let _ = shutdown_keepalive.send(true);
            res.map_err(|e| Box::new(e) as Box<dyn std::error::Error + Send + Sync>)?;
        }
        _ = tokio::signal::ctrl_c() => {
            info!("Received SIGINT (Ctrl-C), initiating graceful shutdown...");
            let _ = shutdown_keepalive.send(true);
            let _ = (&mut serve_fut).await;
        }
        _ = shutdown_rx.changed() => {
            info!("D-Bus Stop received, initiating graceful shutdown...");
            let _ = shutdown_keepalive.send(true);
            let _ = (&mut serve_fut).await;
        }
    }
    let _ = shutdown_keepalive.send(true);
    info!("Shutting down active client virtual displays...");
    displays.shutdown().await;
    is_running.store(false, std::sync::atomic::Ordering::SeqCst);
    tokio::time::sleep(std::time::Duration::from_millis(100)).await;
    Ok(())
}

async fn try_capture_step(
    step: CaptureStep,
    spec: VirtualDisplaySpec,
    frame_pool: &Arc<orbiscreen_core::frame_pool::FramePool>,
) -> Result<FrameSource, DynError> {
    match step {
        CaptureStep::Evdi => {
            let pump = EvdiFramePump::spawn(spec)?;
            info!(
                connector = ?pump.info().connector,
                device_index = pump.info().device_index,
                "Virtual display is open (EVDI DRM active); streaming the evdi framebuffer",
            );
            Ok(FrameSource::Evdi(pump, Arc::clone(frame_pool)))
        }
        CaptureStep::X11Root => {
            let capture = CaptureSession::open_step(
                step,
                spec.width,
                spec.height,
                spec.refresh_rate_hz,
                None,
            )
            .await?;
            info!(backend = ?capture.backend(), "Capture backend open");
            Ok(FrameSource::Capture(capture))
        }
        CaptureStep::KwinVirtual => {
            let mut last_err: Option<DynError> = None;
            for attempt in 1..=3 {
                match CaptureSession::open_step(
                    step,
                    spec.width,
                    spec.height,
                    spec.refresh_rate_hz,
                    None,
                )
                .await
                {
                    Ok(capture) => {
                        orbiscreen_capture::kwin_virtual::disable_stale_portal_virtual_outputs();
                        info!(backend = ?capture.backend(), attempt, "Capture backend open");
                        return Ok(FrameSource::Capture(capture));
                    }
                    Err(e) => {
                        warn!(attempt, "KWin virtual output failed: {e}");
                        last_err = Some(e.into());
                        tokio::time::sleep(std::time::Duration::from_millis(400)).await;
                    }
                }
            }
            Err(last_err.unwrap_or_else(|| "KWin virtual output failed".into()))
        }
        CaptureStep::Portal { .. } => {
            let capture = CaptureSession::open_step(
                step,
                spec.width,
                spec.height,
                spec.refresh_rate_hz,
                None,
            )
            .await?;
            info!(backend = ?capture.backend(), "Capture backend open");
            Ok(FrameSource::Capture(capture))
        }
        CaptureStep::WlrootsVirtual => {
            let vspec = VirtualOutputSpec {
                width: spec.width,
                height: spec.height,
                refresh_rate_hz: spec.refresh_rate_hz,
            };
            let output = tokio::task::spawn_blocking(move || WlrootsVirtualOutput::create(vspec))
                .await
                .map_err(|e| format!("wlroots virtual output task: {e}"))??;
            let output_name = output.name().to_string();
            let session = CaptureSession::open_step(
                CaptureStep::WlrScreencopy,
                spec.width,
                spec.height,
                spec.refresh_rate_hz,
                Some(&output_name),
            )
            .await?;
            info!(backend = ?session.backend(), "Capture backend open");
            Ok(FrameSource::WlrVirtual { session, output })
        }
        CaptureStep::WlrScreencopy => {
            let capture = CaptureSession::open_step(
                step,
                spec.width,
                spec.height,
                spec.refresh_rate_hz,
                None,
            )
            .await?;
            info!(backend = ?capture.backend(), "Capture backend open");
            Ok(FrameSource::Capture(capture))
        }
    }
}

async fn resolve_frame_source(
    preference: CapturePreference,
    caps: &Capabilities,
    spec: VirtualDisplaySpec,
    frame_pool: &Arc<orbiscreen_core::frame_pool::FramePool>,
) -> Result<FrameSource, DynError> {
    let chain = caps.plan(preference);
    let explicit = preference != CapturePreference::Auto;
    info!(
        session = %caps.session,
        compositor = %caps.compositor,
        preferred = %preference,
        chain = ?chain,
        "capture plan resolved from environment capabilities",
    );
    let mut last_err: Option<DynError> = None;
    for step in chain {
        match try_capture_step(step, spec, frame_pool).await {
            Ok(source) => {
                if let Some(e) = last_err {
                    info!(step = %step, "capture step succeeded after earlier failure: {e}");
                }
                return Ok(source);
            }
            Err(e) => {
                if explicit {
                    return Err(e);
                }
                warn!(step = %step, "capture step failed ({e}); trying the next step in the chain");
                last_err = Some(e);
            }
        }
    }
    match last_err {
        Some(e) => {
            eprintln!("\n[Orbiscreen] Capture pipeline failed to initialize automatically: {e}");
            eprintln!("[Orbiscreen] Run 'orbiscreen doctor --fix' to auto-install missing kernel drivers or dependencies.\n");
            Err(e)
        }
        None => {
            eprintln!("\n[Orbiscreen] No capture step is available for this environment.");
            eprintln!("[Orbiscreen] Run 'orbiscreen doctor --fix' to auto-install missing kernel drivers or dependencies.\n");
            Err("no capture step is available for this environment".into())
        }
    }
}

fn display_status_text(status: DisplayStatus) -> &'static str {
    match status {
        DisplayStatus::Compatible => "Compatible (kernel + libevdi OK)",
        DisplayStatus::Outdated => "Outdated (kernel evdi older than libevdi requires)",
        DisplayStatus::KernelModuleMissing => "kernel module missing",
        DisplayStatus::NoDeviceNode => {
            "kernel OK, no evdi device node yet (added by `orbiscreen start` or evdi_ctl)"
        }
    }
}

fn has_binary(name: &str) -> bool {
    let Some(paths) = std::env::var_os("PATH") else {
        return false;
    };
    std::env::split_paths(&paths).any(|dir| {
        std::fs::metadata(dir.join(name))
            .map(|m| {
                use std::os::unix::fs::PermissionsExt as _;
                m.is_file() && m.permissions().mode() & 0o111 != 0
            })
            .unwrap_or(false)
    })
}

async fn portal_available() -> Option<bool> {
    let conn = zbus::Connection::session().await.ok()?;
    let proxy = zbus::Proxy::new(
        &conn,
        "org.freedesktop.DBus",
        "/org/freedesktop/DBus",
        "org.freedesktop.DBus",
    )
    .await
    .ok()?;
    let owned: bool = tokio::time::timeout(
        std::time::Duration::from_secs(2),
        proxy.call::<_, &str, bool>("NameHasOwner", &"org.freedesktop.portal.Desktop"),
    )
    .await
    .ok()?
    .ok()?;
    Some(owned)
}

async fn run_idle_virtual_output(
    mut presence: tokio::sync::watch::Receiver<bool>,
    lease: orbiscreen_capture::VirtualOutputLease,
    input_tx: tokio::sync::mpsc::Sender<orbiscreen_transport::IncomingInput>,
    idr_tx: tokio::sync::mpsc::Sender<()>,
    mut shutdown: tokio::sync::watch::Receiver<bool>,
) {
    if std::env::var_os("ORBISCREEN_NO_PARK").is_some() {
        return;
    }
    const IDLE: std::time::Duration = std::time::Duration::from_secs(30);
    let mut display_up = true;
    let mut had_client = false;
    loop {
        if *shutdown.borrow() {
            break;
        }
        if *presence.borrow_and_update() {
            had_client = true;
            if !display_up {
                display_up =
                    restore_virtual_output(&lease, &idr_tx, &mut presence, &mut shutdown).await;
                if !display_up {
                    tokio::select! {
                        _ = shutdown.changed() => break,
                        _ = tokio::time::sleep(IDLE) => {}
                        res = presence.changed() => {
                            if res.is_err() {
                                break;
                            }
                        }
                    }
                }
                continue;
            }
            tokio::select! {
                _ = shutdown.changed() => break,
                res = presence.changed() => {
                    if res.is_err() {
                        break;
                    }
                }
            }
            continue;
        }
        if !had_client {
            tokio::select! {
                _ = shutdown.changed() => break,
                res = presence.changed() => {
                    if res.is_err() {
                        break;
                    }
                }
            }
            continue;
        }
        tokio::select! {
            _ = shutdown.changed() => break,
            _ = tokio::time::sleep(IDLE) => {}
            res = presence.changed() => {
                if res.is_err() {
                    break;
                }
                continue;
            }
        }
        if *presence.borrow() {
            continue;
        }
        let _ = input_tx.try_send(orbiscreen_transport::IncomingInput::Stylus(
            orbiscreen_input::StylusEvent::Proximity {},
        ));
        if display_up && lease.is_kwin() {
            lease.park().await;
            display_up = false;
        }
    }
}

async fn restore_virtual_output(
    lease: &orbiscreen_capture::VirtualOutputLease,
    idr_tx: &tokio::sync::mpsc::Sender<()>,
    presence: &mut tokio::sync::watch::Receiver<bool>,
    shutdown: &mut tokio::sync::watch::Receiver<bool>,
) -> bool {
    const ATTEMPTS: u32 = 3;
    const BACKOFF: std::time::Duration = std::time::Duration::from_millis(400);
    for attempt in 1..=ATTEMPTS {
        match lease.unpark().await {
            Ok(true) => {
                if let Some(name) = lease.connector_name().await {
                    tokio::spawn(bind_kwin_virtual_inputs(name));
                }
                let _ = idr_tx.try_send(());
                return true;
            }
            Ok(false) => return true,
            Err(e) => {
                warn!(attempt, "could not restore virtual output: {e}");
                if attempt == ATTEMPTS {
                    return false;
                }
                tokio::select! {
                    _ = shutdown.changed() => return false,
                    _ = tokio::time::sleep(BACKOFF) => {}
                    res = presence.changed() => {
                        if res.is_err() || !*presence.borrow() {
                            return false;
                        }
                    }
                }
            }
        }
    }
    false
}

fn kill_lingering_orbiscreen_processes() -> bool {
    let current_pid = std::process::id();
    let mut killed = false;
    if let Ok(entries) = std::fs::read_dir("/proc") {
        for entry in entries.flatten() {
            let path = entry.path();
            if !path.is_dir() {
                continue;
            }
            let Some(file_name) = path.file_name().and_then(|n| n.to_str()) else {
                continue;
            };
            let Ok(pid) = file_name.parse::<u32>() else {
                continue;
            };
            if pid == current_pid {
                continue;
            }
            if let Ok(comm) = std::fs::read_to_string(path.join("comm")) {
                if comm.trim() == "orbiscreen" {
                    let _ = std::process::Command::new("kill")
                        .args(["-TERM", &pid.to_string()])
                        .status();
                    killed = true;
                }
            }
        }
    }
    if killed {
        std::thread::sleep(std::time::Duration::from_millis(150));
        if let Ok(entries) = std::fs::read_dir("/proc") {
            for entry in entries.flatten() {
                let path = entry.path();
                let Some(file_name) = path.file_name().and_then(|n| n.to_str()) else {
                    continue;
                };
                let Ok(pid) = file_name.parse::<u32>() else {
                    continue;
                };
                if pid == current_pid {
                    continue;
                }
                if let Ok(comm) = std::fs::read_to_string(path.join("comm")) {
                    if comm.trim() == "orbiscreen" {
                        let _ = std::process::Command::new("kill")
                            .args(["-KILL", &pid.to_string()])
                            .status();
                    }
                }
            }
        }
    }
    killed
}

fn cleanup_lingering_audio_sinks() {
    let Ok(out) = std::process::Command::new("pactl")
        .args(["list", "modules", "short"])
        .output()
    else {
        return;
    };
    let stdout = String::from_utf8_lossy(&out.stdout);
    let lines: Vec<&str> = stdout.lines().collect();
    for needle in [
        "source_name=orbiscreen_mic",
        "sink_name=orbiscreen_mic_sink",
        "sink_name=orbiscreen_audio",
    ] {
        for line in &lines {
            if line.contains(needle) {
                if let Some(mod_id) = line.split_whitespace().next() {
                    let _ = std::process::Command::new("pactl")
                        .args(["unload-module", mod_id])
                        .status();
                }
            }
        }
    }
}

pub(crate) fn pointer_frame_for(
    output: Option<&str>,
    width: u32,
    height: u32,
) -> Option<orbiscreen_input::PointerFrame> {
    let name = output?;
    orbiscreen_capture::kwin_virtual::pointer_frame(name, width, height).map(
        |(origin_x, origin_y, workspace_width, workspace_height)| orbiscreen_input::PointerFrame {
            origin_x,
            origin_y,
            workspace_width,
            workspace_height,
        },
    )
}

async fn bind_kwin_virtual_inputs(preferred_output: String) {
    for _attempt in 0..6 {
        tokio::time::sleep(std::time::Duration::from_millis(120)).await;
        let Some(target_output) = orbiscreen_capture::kwin_virtual::preferred_tablet_output(Some(
            preferred_output.as_str(),
        )) else {
            continue;
        };
        if let Ok(conn) = zbus::Connection::session().await {
            let bound = crate::client_display::bind_named_kwin_devices(
                &conn,
                target_output.as_str(),
                |name| {
                    (name.starts_with("Orbiscreen Virtual") || name.starts_with("OrbiScreen-"))
                        && (name.contains("Touchscreen") || name.contains("Tablet"))
                },
            )
            .await;
            if bound >= 2 {
                return;
            }
        }
    }
}

async fn run_doctor(json: bool) -> ExitCode {
    let caps = Capabilities::from_env();
    let chain = caps.auto_chain();
    let display_status = orbiscreen_display::probe();
    let input = orbiscreen_input::detect_backend();
    let uinput_writable = std::fs::OpenOptions::new()
        .write(true)
        .open("/dev/uinput")
        .is_ok();
    let pactl = has_binary("pactl");
    let audio_sink = std::process::Command::new("pactl")
        .args(["list", "sinks", "short"])
        .output()
        .ok()
        .map(|out| String::from_utf8_lossy(&out.stdout).contains("orbiscreen_audio"))
        .unwrap_or(false);
    let audio_source = std::process::Command::new("pactl")
        .args(["list", "sources", "short"])
        .output()
        .ok()
        .map(|out| String::from_utf8_lossy(&out.stdout).contains("orbiscreen_mic"))
        .unwrap_or(false);
    let swaymsg = has_binary("swaymsg");
    let hyprctl = has_binary("hyprctl");
    let cosmic_comp = has_binary("cosmic-comp");
    let cosmic_randr = has_binary("cosmic-randr");
    let wlr_virtual_ipc = orbiscreen_capture::wlr_virtual_output::detect_ipc_kind();
    let usb = usb_doctor_report();
    let portal_state = orbiscreen_core::portal_state::load_portal_state();
    let screencast_saved = portal_state.screencast_restore_token.is_some();
    let input_saved = portal_state.remote_desktop_restore_token.is_some();
    let portal = match caps.session {
        orbiscreen_core::session::SessionType::Wayland => portal_available().await,
        _ => None,
    };

    let is_kwin_native = caps.compositor == orbiscreen_core::session::Compositor::Kde
        || chain.iter().any(|s| matches!(s, CaptureStep::KwinVirtual));
    let is_wlr_native = wlr_virtual_ipc.is_some()
        || chain
            .iter()
            .any(|s| matches!(s, CaptureStep::WlrootsVirtual));

    let (display_backend_name, display_backend_kind) = if is_kwin_native {
        (
            "Native (KWin Virtual)",
            orbiscreen_core::report::DisplayBackendKind::NativeKwin,
        )
    } else if is_wlr_native {
        (
            "Native (wlroots)",
            orbiscreen_core::report::DisplayBackendKind::NativeWlroots,
        )
    } else {
        let kind = match display_status {
            orbiscreen_display::DisplayStatus::Compatible => {
                orbiscreen_core::report::DisplayBackendKind::EvdiCompatible
            }
            orbiscreen_display::DisplayStatus::Outdated => {
                orbiscreen_core::report::DisplayBackendKind::EvdiOutdated
            }
            orbiscreen_display::DisplayStatus::KernelModuleMissing => {
                orbiscreen_core::report::DisplayBackendKind::EvdiMissing
            }
            orbiscreen_display::DisplayStatus::NoDeviceNode => {
                orbiscreen_core::report::DisplayBackendKind::EvdiNoDeviceNode
            }
        };
        (display_status_text(display_status), kind)
    };

    if json {
        let report = serde_json::json!({
            "session": caps.session.to_string(),
            "compositor": caps.compositor.to_string(),
            "current_desktop": caps.current_desktop,
            "capture_plan": chain.iter().map(|s| s.to_string()).collect::<Vec<_>>(),
            "display_backend": display_backend_name,
            "display_backend_kind": display_backend_kind,
            "input_backend": format!("{input:?}"),
            "uinput_writable": uinput_writable,
            "pactl": pactl,
            "audio_sink": audio_sink,
            "audio_source": audio_source,
            "portal_on_session_bus": portal,
            "screencast_saved_token": screencast_saved,
            "remote_desktop_saved_token": input_saved,
            "swaymsg": swaymsg,
            "hyprctl": hyprctl,
            "cosmic_comp": cosmic_comp,
            "cosmic_randr": cosmic_randr,
            "wlroots_virtual_output_ipc": wlr_virtual_ipc.map(|k| k.to_string()),
            "usb": {
                "devices": usb.devices,
                "aoa_ready": usb.aoa_ready,
                "permission_denied": usb.permission_denied,
            },
        });
        println!("{report}");
        return ExitCode::SUCCESS;
    }

    ui::print_banner();
    println!();
    ui::print_card_header("System Diagnostics & Compatibility");

    let session_name = match caps.session {
        orbiscreen_core::session::SessionType::Wayland => "Wayland",
        orbiscreen_core::session::SessionType::X11 => "X11",
        orbiscreen_core::session::SessionType::Unknown => "Unknown",
    };
    let session_str = format!(
        "{}{}",
        session_name,
        caps.current_desktop
            .as_deref()
            .map(|d| format!(" (XDG_CURRENT_DESKTOP={d})"))
            .unwrap_or_default(),
    );
    ui::print_card_row("Session / Desktop", &session_str);
    ui::print_card_row("Compositor", &caps.compositor.to_string());

    let plan_str = chain
        .iter()
        .map(|s| match s {
            CaptureStep::KwinVirtual => "KWin Virtual",
            CaptureStep::WlrootsVirtual => "wlroots Virtual",
            CaptureStep::WlrScreencopy => "wlroots Screencopy",
            CaptureStep::Portal { .. } => "Portal",
            CaptureStep::Evdi => "EVDI",
            CaptureStep::X11Root => "X11 Root",
        })
        .collect::<Vec<_>>()
        .join(" ➔ ");
    ui::print_card_row("Capture Pipeline", &plan_str);

    let display_str = if is_kwin_native {
        format!("{} Native (KWin Virtual)", ui::badge_ok())
    } else if is_wlr_native {
        let ipc_label = wlr_virtual_ipc
            .map(|k| k.to_string())
            .unwrap_or_else(|| "wlroots".to_string());
        format!("{} Native ({ipc_label})", ui::badge_ok())
    } else {
        match display_status {
            DisplayStatus::Compatible => {
                format!("{} Compatible (Kernel + libevdi)", ui::badge_ok())
            }
            DisplayStatus::Outdated => format!(
                "{} Outdated (Kernel evdi older than libevdi)",
                ui::badge_warn()
            ),
            DisplayStatus::KernelModuleMissing => {
                format!("{} Kernel module missing", ui::badge_warn())
            }
            DisplayStatus::NoDeviceNode => {
                format!("{} Kernel OK, no evdi device node yet", ui::badge_info())
            }
        }
    };
    ui::print_card_row("Virtual Display", &display_str);

    let uinput_str = if uinput_writable {
        format!("{} Writable (/dev/uinput)", ui::badge_ok())
    } else {
        format!("{} Needs root or uinput group", ui::badge_warn())
    };
    ui::print_card_row("Input Injection", &uinput_str);

    let audio_str = if audio_sink {
        format!("{} Virtual (Orbiscreen Audio)", ui::badge_ok())
    } else if pactl {
        format!(
            "{} Default monitor (sink not created yet)",
            ui::badge_info()
        )
    } else {
        format!("{} pactl not found", ui::badge_warn())
    };
    ui::print_card_row("Audio Output", &audio_str);

    let audio_in_str = if audio_source {
        format!("{} Virtual (Orbiscreen Microphone)", ui::badge_ok())
    } else if pactl {
        format!(
            "{} Default source (created when the phone connects)",
            ui::badge_info()
        )
    } else {
        format!("{} pactl not found", ui::badge_warn())
    };
    ui::print_card_row("Audio Input", &audio_in_str);

    let portal_str = match portal {
        Some(true) => format!("{} Active (org.freedesktop.portal.Desktop)", ui::badge_ok()),
        Some(false) => format!("{} Missing (Install xdg-desktop-portal)", ui::badge_warn()),
        None => {
            if caps.session == orbiscreen_core::session::SessionType::Wayland {
                format!("{} Unchecked (Session bus not connected)", ui::badge_info())
            } else {
                format!("{} Not applicable (X11)", ui::badge_info())
            }
        }
    };
    ui::print_card_row("Desktop Portal", &portal_str);

    let grants_str = format!(
        "Screencast: {} · Remote Input: {}",
        if screencast_saved {
            "Saved (Reused)"
        } else {
            "Prompt on start"
        },
        if input_saved {
            "Saved (Reused)"
        } else {
            "Prompt on start"
        },
    );
    ui::print_card_row("Saved Grants", &grants_str);

    let tools_str = match caps.compositor {
        orbiscreen_core::session::Compositor::Kde => "KWin D-Bus (Native)".to_string(),
        orbiscreen_core::session::Compositor::Gnome => "Mutter Portal (Native)".to_string(),
        orbiscreen_core::session::Compositor::Cosmic => format!(
            "cosmic-comp: {} · cosmic-randr: {}",
            if cosmic_comp { "Found" } else { "No" },
            if cosmic_randr { "Found" } else { "No" },
        ),
        _ => format!(
            "swaymsg: {} · hyprctl: {}",
            if swaymsg { "Found" } else { "No" },
            if hyprctl { "Found" } else { "No" },
        ),
    };
    ui::print_card_row("Compositor Tools", &tools_str);

    let usb_str = if usb.aoa_ready {
        format!("{} Active (AOA Stream Ready)", ui::badge_ok())
    } else if usb.permission_denied {
        format!(
            "{} Permission denied (Udev rule required)",
            ui::badge_warn()
        )
    } else {
        match usb.devices.as_slice() {
            [] => format!("{} Hot-plug ready (No device connected)", ui::badge_ok()),
            [only] => format!("{} Device connected ({only})", ui::badge_ok()),
            many => format!("{} Devices connected ({})", ui::badge_ok(), many.join(", ")),
        }
    };
    ui::print_card_row("USB Direct / Cable", &usb_str);
    ui::print_card_footer();

    if usb.permission_denied {
        println!();
        println!(
            "  {} To enable direct USB cable streaming for regular users without root:",
            ui::badge_info()
        );
        println!("     echo 'SUBSYSTEM==\"usb\", ATTR{{idVendor}}==\"18d1\", MODE=\"0666\", TAG+=\"uaccess\"' | sudo tee /etc/udev/rules.d/99-orbiscreen-usb.rules");
        println!("     sudo udevadm control --reload-rules && sudo udevadm trigger");
    }
    println!();
    ExitCode::SUCCESS
}

fn usb_doctor_report() -> orbiscreen_core::report::UsbReport {
    let mut devices = Vec::new();
    let mut aoa_ready = false;
    let mut permission_denied = false;
    let usb_devs = orbiscreen_transport::aoa::scan_usb_devices();
    for dev in &usb_devs {
        if dev.vendor_id == 0x1d6b {
            continue;
        }
        let is_acc = orbiscreen_transport::aoa::is_google_accessory(dev.vendor_id, dev.product_id);
        let is_cand = orbiscreen_transport::aoa::is_android_candidate(dev);
        if !is_acc && !is_cand {
            continue;
        }

        let writable = std::fs::OpenOptions::new()
            .read(true)
            .write(true)
            .open(&dev.dev_node)
            .is_ok();

        if !writable {
            permission_denied = true;
        }

        if is_acc {
            aoa_ready = writable;
            let status = if writable {
                "Ready"
            } else {
                "Udev rule needed"
            };
            devices.push(format!(
                "Google Accessory ({:04x}:{:04x} - {status})",
                dev.vendor_id, dev.product_id
            ));
        } else {
            let prod = std::fs::read_to_string(dev.sysfs_path.join("product"))
                .unwrap_or_else(|_| format!("{:04x}:{:04x}", dev.vendor_id, dev.product_id))
                .trim()
                .to_owned();
            let mfg = std::fs::read_to_string(dev.sysfs_path.join("manufacturer"))
                .unwrap_or_default()
                .trim()
                .to_owned();
            let name = if !mfg.is_empty() && !prod.is_empty() {
                format!("{mfg} {prod}")
            } else if !prod.is_empty() {
                prod
            } else {
                format!("{:04x}:{:04x}", dev.vendor_id, dev.product_id)
            };
            let mut blocking = orbiscreen_transport::aoa::blocking_kernel_drivers(&dev.sysfs_path);
            blocking.sort();
            blocking.dedup();
            let status = if !writable {
                "Udev rule needed".to_owned()
            } else if !blocking.is_empty() {
                format!("In use by kernel driver: {}", blocking.join(", "))
            } else {
                "Plug & Play".to_owned()
            };
            devices.push(format!("{name} ({status})"));
        }
    }

    orbiscreen_core::report::UsbReport {
        devices,
        aoa_ready,
        permission_denied,
    }
}

#[derive(Debug)]
enum EvdiFixPlan {
    Install {
        package_manager: &'static str,
        install_cmd: Vec<String>,
    },
    Manual {
        package_manager: &'static str,
        instructions: &'static str,
    },
}

fn detect_evdi_fix_plan() -> Option<EvdiFixPlan> {
    let os_release = std::fs::read_to_string("/etc/os-release").unwrap_or_default();
    let pacman_pkg = if is_arch_family(&os_release) {
        pacman_sync_package(&["evdi", "evdi-dkms"])
    } else {
        None
    };
    evdi_fix_plan(&os_release, detect_aur_helper(), pacman_pkg)
}

fn is_arch_family(os_release: &str) -> bool {
    let os_release = os_release.to_ascii_lowercase();
    os_release
        .lines()
        .filter_map(|line| {
            line.strip_prefix("id=")
                .or_else(|| line.strip_prefix("id_like="))
        })
        .flat_map(|line| line.trim_matches('"').split_ascii_whitespace())
        .any(|t| matches!(t, "arch" | "cachyos" | "endeavouros" | "manjaro" | "garuda"))
}

fn detect_aur_helper() -> Option<&'static str> {
    let path = std::env::var_os("PATH")?;
    aur_helper_in_path(&path)
}

fn aur_helper_in_path(path: &std::ffi::OsStr) -> Option<&'static str> {
    const HELPERS: [&str; 4] = ["yay", "paru", "pikaur", "trizen"];
    HELPERS
        .into_iter()
        .find(|helper| std::env::split_paths(path).any(|dir| is_executable(&dir.join(helper))))
}

fn is_executable(path: &std::path::Path) -> bool {
    use std::os::unix::fs::PermissionsExt as _;
    std::fs::metadata(path)
        .map(|m| m.is_file() && m.permissions().mode() & 0o111 != 0)
        .unwrap_or(false)
}

fn pacman_sync_package(candidates: &[&'static str]) -> Option<&'static str> {
    candidates
        .iter()
        .copied()
        .find(|package| pacman_sync_has(package))
}

fn pacman_sync_has(package: &str) -> bool {
    std::process::Command::new("pacman")
        .args(["-Si", package])
        .stdout(std::process::Stdio::null())
        .stderr(std::process::Stdio::null())
        .status()
        .map(|status| status.success())
        .unwrap_or(false)
}

fn evdi_fix_plan(
    os_release: &str,
    aur_helper: Option<&'static str>,
    pacman_pkg: Option<&'static str>,
) -> Option<EvdiFixPlan> {
    let os_release = os_release.to_ascii_lowercase();
    let id = os_release
        .lines()
        .find_map(|line| line.strip_prefix("id="))
        .unwrap_or("")
        .trim_matches('"');
    let id_like = os_release
        .lines()
        .find_map(|line| line.strip_prefix("id_like="))
        .unwrap_or("")
        .trim_matches('"');
    let tokens: Vec<&str> = std::iter::once(id)
        .chain(id_like.split_ascii_whitespace())
        .collect();

    if tokens
        .iter()
        .any(|t| matches!(*t, "fedora" | "rhel" | "centos"))
    {
        return Some(EvdiFixPlan::Install {
            package_manager: "dnf",
            install_cmd: ["sudo", "dnf", "install", "-y", "evdi"]
                .into_iter()
                .map(String::from)
                .collect(),
        });
    }
    if tokens.iter().any(|t| matches!(*t, "opensuse" | "suse")) {
        return Some(EvdiFixPlan::Install {
            package_manager: "zypper",
            install_cmd: ["sudo", "zypper", "install", "-y", "evdi"]
                .into_iter()
                .map(String::from)
                .collect(),
        });
    }
    if tokens.iter().any(|t| {
        matches!(
            *t,
            "arch" | "cachyos" | "endeavouros" | "manjaro" | "garuda"
        )
    }) {
        if let Some(package) = pacman_pkg {
            return Some(EvdiFixPlan::Install {
                package_manager: "pacman",
                install_cmd: ["sudo", "pacman", "-S", "--noconfirm", package]
                    .into_iter()
                    .map(String::from)
                    .collect(),
            });
        }
        return Some(match aur_helper {
            Some(helper) => EvdiFixPlan::Install {
                package_manager: "aur",
                install_cmd: [
                    helper.to_string(),
                    "-S".to_string(),
                    "--noconfirm".to_string(),
                    "evdi-dkms".to_string(),
                ]
                .into_iter()
                .collect(),
            },
            None => EvdiFixPlan::Manual {
                package_manager: "pacman (AUR)",
                instructions: "evdi is not in the configured pacman repositories; install it from the AUR:\n    yay -S evdi-dkms   (or paru -S evdi-dkms)\n  or build the module from source:\n    bash scripts/install-evdi-module.sh",
            },
        });
    }
    if tokens.iter().any(|t| {
        matches!(
            *t,
            "debian" | "ubuntu" | "linuxmint" | "pop" | "elementary" | "zorin" | "cosmic"
        )
    }) {
        return Some(EvdiFixPlan::Install {
            package_manager: "apt",
            install_cmd: [
                "sudo",
                "apt-get",
                "install",
                "-y",
                "evdi-dkms",
                "dkms",
                "linux-headers-generic",
            ]
            .into_iter()
            .map(String::from)
            .collect(),
        });
    }
    None
}

fn confirm_with_user() -> bool {
    use std::io::{BufRead as _, Write as _};
    print!("proceed? [y/N] ");
    let _ = std::io::stdout().flush();
    let mut line = String::new();
    if std::io::stdin().lock().read_line(&mut line).is_err() {
        return false;
    }
    matches!(line.trim().to_ascii_lowercase().as_str(), "y" | "yes")
}

const UDEV_RULES_DATA: &str = include_str!("../../../data/99-orbiscreen-usb.rules");

async fn run_doctor_fix(assume_yes: bool) -> ExitCode {
    let usb = usb_doctor_report();
    let mut udev_fixed = false;
    if usb.permission_denied {
        println!("[doctor --fix] USB direct streaming requires udev rules for non-root access.");
        println!("[doctor --fix] target file: /etc/udev/rules.d/99-orbiscreen-usb.rules");
        let proceed = assume_yes || confirm_with_user();
        if proceed {
            let script = format!(
                "cat << 'EOF' > /etc/udev/rules.d/99-orbiscreen-usb.rules\n{}\nEOF\nudevadm control --reload-rules && udevadm trigger",
                UDEV_RULES_DATA.trim()
            );
            let res = std::process::Command::new("pkexec")
                .arg("sh")
                .arg("-c")
                .arg(&script)
                .status()
                .or_else(|_| {
                    std::process::Command::new("sudo")
                        .arg("sh")
                        .arg("-c")
                        .arg(&script)
                        .status()
                });
            match res {
                Ok(s) if s.success() => {
                    println!("[doctor --fix] udev rules installed successfully.");
                    udev_fixed = true;
                }
                _ => {
                    println!("[doctor --fix] could not install udev rules automatically; run manually:\n    sudo cp data/99-orbiscreen-usb.rules /etc/udev/rules.d/ && sudo udevadm control --reload-rules && sudo udevadm trigger");
                }
            }
        }
    }

    let caps = Capabilities::from_env();
    let chain = caps.auto_chain();
    if caps.compositor == orbiscreen_core::session::Compositor::Kde
        || chain.iter().any(|s| matches!(s, CaptureStep::KwinVirtual))
    {
        println!("[doctor --fix] KWin Virtual display is native on this system; no kernel module required.");
        return if udev_fixed || !usb.permission_denied {
            ExitCode::SUCCESS
        } else {
            ExitCode::from(1)
        };
    }
    if orbiscreen_capture::wlr_virtual_output::detect_ipc_kind().is_some()
        || chain
            .iter()
            .any(|s| matches!(s, CaptureStep::WlrootsVirtual))
    {
        println!("[doctor --fix] wlroots virtual display is native on this system; no kernel module required.");
        return if udev_fixed || !usb.permission_denied {
            ExitCode::SUCCESS
        } else {
            ExitCode::from(1)
        };
    }
    let display_status = orbiscreen_display::probe();
    match display_status {
        DisplayStatus::Compatible => {
            println!("[doctor --fix] evdi is already available, nothing to do");
            return ExitCode::SUCCESS;
        }
        DisplayStatus::NoDeviceNode => {
            println!(
                "[doctor --fix] evdi kernel + library are OK; a device node appears once the \
                 daemon starts one (`orbiscreen start`). nothing to do"
            );
            return ExitCode::SUCCESS;
        }
        DisplayStatus::Outdated => {
            println!(
                "[doctor --fix] the loaded evdi module is older than libevdi requires; \
                 update/rebuild evdi, then reboot"
            );
            return ExitCode::from(1);
        }
        DisplayStatus::KernelModuleMissing => {}
    }

    let Some(plan) = detect_evdi_fix_plan() else {
        println!(
            "[doctor --fix] could not detect a supported distribution (/etc/os-release); \
             build evdi from source instead:\n    bash scripts/install-evdi-module.sh"
        );
        return ExitCode::from(1);
    };
    let (package_manager, install_cmd) = match plan {
        EvdiFixPlan::Install {
            package_manager,
            install_cmd,
        } => (package_manager, install_cmd),
        EvdiFixPlan::Manual {
            package_manager,
            instructions,
        } => {
            println!(
                "[doctor --fix] evdi kernel module is missing; distro detected ({package_manager})"
            );
            println!("[doctor --fix] {instructions}");
            return ExitCode::from(1);
        }
    };
    println!("[doctor --fix] evdi kernel module is missing; distro detected ({package_manager})");
    println!("[doctor --fix] will run: {}", install_cmd.join(" "));
    if !assume_yes && !confirm_with_user() {
        println!("[doctor --fix] aborted by the user");
        return ExitCode::from(1);
    }

    let Some((program, args)) = install_cmd.split_first() else {
        eprintln!("[doctor --fix] the detected fix plan has an empty install command");
        return ExitCode::from(1);
    };
    let program = program.to_string();
    let args = args.to_vec();
    let program_label = program.clone();
    let status = match tokio::task::spawn_blocking(move || {
        std::process::Command::new(&program).args(&args).status()
    })
    .await
    {
        Ok(Ok(status)) => status,
        Ok(Err(e)) => {
            eprintln!("[doctor --fix] failed to run {program_label}: {e}");
            return ExitCode::from(1);
        }
        Err(_) => {
            eprintln!("[doctor --fix] install task aborted");
            return ExitCode::from(1);
        }
    };
    if !status.success() {
        eprintln!(
            "[doctor --fix] {program_label} exited with {status}; the package may not exist \
             for this distro; try: bash scripts/install-evdi-module.sh"
        );
        return ExitCode::from(1);
    }

    let status = tokio::task::spawn_blocking(|| {
        std::process::Command::new("sudo")
            .args(["modprobe", "evdi"])
            .status()
    })
    .await;
    match status {
        Ok(Ok(s)) if s.success() => {}
        Ok(Ok(s)) => {
            eprintln!("[doctor --fix] modprobe evdi failed: {s}");
            return ExitCode::from(1);
        }
        Ok(Err(e)) => {
            eprintln!("[doctor --fix] failed to run modprobe: {e}");
            return ExitCode::from(1);
        }
        Err(_) => {
            eprintln!("[doctor --fix] modprobe task aborted");
            return ExitCode::from(1);
        }
    }

    match orbiscreen_display::probe() {
        DisplayStatus::Compatible | DisplayStatus::NoDeviceNode => {
            println!("[doctor --fix] evdi module loaded successfully");
            ExitCode::SUCCESS
        }
        other => {
            eprintln!(
                "[doctor --fix] module still not ready after install ({}); a reboot may be \
                 required",
                display_status_text(other)
            );
            ExitCode::from(1)
        }
    }
}

async fn run_start(
    cfg: Config,
    no_mdns: bool,
) -> Result<(), Box<dyn std::error::Error + Send + Sync>> {
    let gop_on_demand = gop_on_demand_from_env();
    let spec = VirtualDisplaySpec {
        width: cfg.display.width,
        height: cfg.display.height,
        refresh_rate_hz: cfg.display.refresh_rate_hz,
    };

    let is_running = std::sync::Arc::new(std::sync::atomic::AtomicBool::new(true));
    cleanup_lingering_audio_sinks();

    info!(
        "Orbiscreen starting - display {w}x{h}@{hz}Hz, encoder preferred = {enc}",
        w = spec.width,
        h = spec.height,
        hz = spec.refresh_rate_hz,
        enc = cfg.encode.preferred_encoder,
    );

    let preference = cfg.capture.preference();
    let caps = Capabilities::from_env();
    if uses_per_client_kwin(preference, &caps) {
        return run_start_per_client(cfg, no_mdns, gop_on_demand).await;
    }
    let frame_pool = orbiscreen_core::frame_pool::FramePool::new();
    let source = resolve_frame_source(preference, &caps, spec, &frame_pool).await?;
    let virtual_output = source.virtual_output_lease();

    let actual_dims = source.actual_dimensions();
    let backend_name = source.backend_name();
    info!(
        stream_width = actual_dims.0,
        stream_height = actual_dims.1,
        "stream dimensions established from source"
    );

    let captured_output_name = source.virtual_output_name().await;
    if let Some(name) = captured_output_name.clone() {
        info!(output = %name, "routing tablet input to KWin output");
        let output_w = actual_dims.0;
        let output_h = actual_dims.1;
        let output_hz = spec.refresh_rate_hz;
        tokio::spawn(async move {
            orbiscreen_capture::kwin_virtual::ensure_output_enabled(
                &name, output_w, output_h, output_hz,
            )
            .await;
        });
    } else if virtual_output.is_kwin() {
        warn!("no virtual output to pin tablet input to; touch will land on the laptop screens");
    }
    let target_kwin_output = captured_output_name.clone();
    let (injector_tx, injector_rx) = tokio::sync::oneshot::channel::<InputInjector>();
    let input_spec = VirtualTouchscreenSpec {
        width: spec.width,
        height: spec.height,
        output_name: captured_output_name.clone(),
        device_label: None,
        pointer_frame: pointer_frame_for(captured_output_name.as_deref(), spec.width, spec.height),
    };
    tokio::spawn(async move {
        match InputInjector::open_async(input_spec).await {
            Ok(inj) => {
                info!(backend = ?inj.backend(), "Input injector open");
                let _ = injector_tx.send(inj);
                if let Some(name) = target_kwin_output {
                    bind_kwin_virtual_inputs(name).await;
                }
            }
            Err(e) => {
                warn!(
                    "input injection unavailable ({e}); streaming continues without remote control"
                );
            }
        }
    });

    let encoder_kind = cfg.encode.preferred_kind();
    let mut encoder = Encoder::new(EncodeParams {
        kind: encoder_kind,
        bitrate_kbps: cfg.encode.bitrate_kbps,
        width: actual_dims.0,
        height: actual_dims.1,
        framerate: spec.refresh_rate_hz,
        gop_on_demand,
    })?;
    let encoder_name = encoder.kind().as_str();
    let mut encoded_rx = encoder.subscribe().ok_or("encoder returned no rx")?;
    let encoder = Arc::new(encoder);
    let (idr_tx, idr_rx) = mpsc::channel::<()>(8);
    let _idr_pump = pipeline::spawn_idr_pump(idr_rx, Arc::clone(&encoder));

    let stats = std::sync::Arc::new(Stats::default());

    let (shutdown_tx, shutdown_rx) = tokio::sync::watch::channel(false);
    let pairing = std::sync::Arc::new(
        orbiscreen_transport::pairing::PairingRegistry::load()
            .map_err(|e| format!("pairing registry: {e}"))?,
    );
    let dbus_handles = std::sync::Arc::new(dbus::DaemonHandles {
        owner_uid: dbus::current_uid(),
        is_running: is_running.clone(),
        stats: stats.clone(),
        config: std::sync::RwLock::new(cfg.clone()),
        encoder: encoder_name,
        encoder_in_use: std::sync::Arc::new(std::sync::RwLock::new(Some(encoder_name))),
        capture_backend: backend_name,
        shutdown_tx,
        displays: None,
        pairing: pairing.clone(),
    });
    tokio::spawn(async move {
        if let Err(e) = dbus::run_dbus_server(dbus_handles).await {
            warn!("D-Bus session service init failed (is D-Bus running?): {e}");
        }
    });
    let (video_tx, video_rx) = mpsc::channel::<H264Packet>(32);
    let encoder_dump = match std::env::var("ORBISCREEN_ENCODER_DUMP") {
        Ok(path) => match std::fs::OpenOptions::new()
            .create(true)
            .append(true)
            .open(&path)
        {
            Ok(file) => Some(file),
            Err(e) => {
                warn!("ORBISCREEN_ENCODER_DUMP={path} could not be opened: {e}");
                None
            }
        },
        Err(_) => None,
    };
    let frame_pump = tokio::spawn(async move {
        let mut timestamps = pipeline::TimestampBase::default();
        let mut dump_file = encoder_dump;
        let mut chunks: u64 = 0;
        let mut keyframes: u64 = 0;
        let mut bytes: u64 = 0;
        let mut reported_first = false;
        let mut window = std::time::Instant::now();
        while let Some(chunk) = encoded_rx.recv().await {
            let packet = timestamps.normalize(chunk);
            let is_key = packet.is_keyframe;
            bytes = bytes.saturating_add(packet.bytes.len() as u64);
            chunks = chunks.saturating_add(1);
            if is_key {
                keyframes = keyframes.saturating_add(1);
            }
            if !reported_first {
                reported_first = true;
                info!(
                    keyframe = is_key,
                    bytes = packet.bytes.len(),
                    "encoder emitted its first chunk"
                );
            }
            if let Some(file) = dump_file.as_mut() {
                use std::io::Write;
                let _ = file.write_all(&packet.bytes);
            }
            if video_tx.send(packet).await.is_err() {
                break;
            }
            if window.elapsed() >= std::time::Duration::from_secs(5) {
                info!(chunks, keyframes, bytes, "encoder probe over the last 5s");
                chunks = 0;
                keyframes = 0;
                bytes = 0;
                window = std::time::Instant::now();
            }
        }
    });

    let cap_dims = actual_dims;
    let frame_count = std::sync::Arc::new(std::sync::atomic::AtomicU64::new(0));
    let fc = frame_count.clone();
    let encoder_for_pump = Arc::clone(&encoder);
    let source_paces_itself = matches!(source, FrameSource::Evdi(..));
    let mut source = source;
    let cap_pump = tokio::spawn(async move {
        pipeline::run_capture_pump(
            &mut source,
            encoder_for_pump,
            pipeline::CapturePumpConfig {
                refresh_hz: (!source_paces_itself).then_some(spec.refresh_rate_hz),
                shutdown: None,
                frame_count: Some(fc),
            },
        )
        .await;
    });

    let enc_check = frame_count.clone();
    let watchdog = tokio::spawn(async move {
        loop {
            tokio::time::sleep(std::time::Duration::from_secs(5)).await;
            let n = enc_check.load(std::sync::atomic::Ordering::Relaxed);
            if n == 0 {
                warn!(
                    "no frames captured yet - compositor may not be drawing on the virtual \
                     display (evdi) or the portal is not delivering buffers"
                );
            } else {
                break;
            }
        }
    });

    let (input_tx, mut input_rx) = mpsc::channel::<orbiscreen_transport::IncomingInput>(1024);
    {
        let presence = stats.subscribe_presence();
        let idle_input = input_tx.clone();
        let idle_idr = idr_tx.clone();
        let idle_shutdown = shutdown_rx.clone();
        let idle_lease = virtual_output;
        tokio::spawn(async move {
            run_idle_virtual_output(presence, idle_lease, idle_input, idle_idr, idle_shutdown)
                .await;
        });
    }
    let input_pump = tokio::spawn(async move {
        let (cap_w, cap_h) = cap_dims;
        let mut injector: Option<InputInjector> = None;
        let mut pending_rx = Some(injector_rx);
        let mut warned_no_injector = false;
        while let Some(event) = input_rx.recv().await {
            if injector.is_none() {
                if let Some(rx) = pending_rx.as_mut() {
                    match rx.try_recv() {
                        Ok(inj) => {
                            info!("input injector is now active");
                            injector = Some(inj);
                            pending_rx = None;
                            warned_no_injector = false;
                        }
                        Err(tokio::sync::oneshot::error::TryRecvError::Closed) => {
                            pending_rx = None;
                        }
                        Err(tokio::sync::oneshot::error::TryRecvError::Empty) => {}
                    }
                }
            }
            let Some(inj) = injector.as_mut() else {
                if !warned_no_injector {
                    warn!("input event received but no injector is available yet; dropping events until the portal responds");
                    warned_no_injector = true;
                }
                continue;
            };
            crate::pipeline::dispatch_input(inj, event, |x, y| {
                crate::pipeline::scale_point(x, y, spec.width, spec.height, cap_w, cap_h)
            })
            .await;
        }
    });

    let client_dir = resolve_client_dir();
    let token_to_use = load_or_create_token();

    let host_state = std::sync::Arc::new(orbiscreen_core::host_state::HostActivity::new());
    tokio::spawn(host_state::run(host_state.clone(), shutdown_rx.clone()));
    let transport = Transport::with_token(
        ServerConfig {
            signaling_port: cfg.transport.signaling_port,
            client_web_dir: client_dir.clone(),
            enable_usb_supervisors: true,
            output_connector: Some("Virtual-ORBISCREEN".to_string()),
        },
        input_tx,
        Some(token_to_use),
    )
    .with_pairing(pairing.clone())
    .with_host_state(host_state);
    let token = transport.token().to_owned();
    info!("stream authentication enabled");

    let _mdns = if !no_mdns && cfg.transport.mdns_advertise {
        match orbiscreen_transport::mdns::Advertiser::register(
            &orbiscreen_transport::ServiceDescriptor {
                instance: hostname::get()
                    .ok()
                    .and_then(|h| h.into_string().ok())
                    .unwrap_or_else(|| "orbiscreen-host".into()),
                port: cfg.transport.signaling_port,
            },
        ) {
            Ok(a) => Some(a),
            Err(e) => {
                warn!("mDNS advertise failed (non-fatal): {e}");
                None
            }
        }
    } else {
        None
    };

    ui::print_banner();
    let display_info = format!(
        "{}x{} @ {}Hz",
        actual_dims.0, actual_dims.1, spec.refresh_rate_hz
    );
    ui::print_startup_card(
        &display_info,
        encoder_name,
        backend_name,
        cfg.transport.signaling_port,
        &token,
        true,
    );

    if let Err(e) = transport
        .serve(
            video_rx,
            stats,
            actual_dims.0,
            actual_dims.1,
            spec.refresh_rate_hz,
            encoder_name,
            shutdown_rx,
            Some(idr_tx),
            None,
        )
        .await
    {
        return Err(Box::new(e));
    }
    is_running.store(false, std::sync::atomic::Ordering::SeqCst);
    encoder.stop();
    cap_pump.abort();
    frame_pump.abort();
    input_pump.abort();
    watchdog.abort();
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn an_all_zero_frame_is_black() {
        let data = vec![0u8; 640 * 480 * 4];
        assert!(crate::pipeline::frame_looks_black(&data));
    }

    #[test]
    fn an_opaque_black_frame_is_black() {
        let mut data = vec![0u8; 64 * 64 * 4];
        for pixel in data.as_chunks_mut::<4>().0 {
            pixel[3] = 255;
        }
        assert!(crate::pipeline::frame_looks_black(&data));
    }

    #[test]
    fn a_coloured_frame_is_not_black() {
        let mut data = vec![0u8; 64 * 64 * 4];
        for pixel in data.as_chunks_mut::<4>().0 {
            pixel[0] = 200;
            pixel[1] = 120;
            pixel[2] = 40;
            pixel[3] = 255;
        }
        assert!(!crate::pipeline::frame_looks_black(&data));
    }

    #[test]
    fn a_mostly_black_frame_with_one_lit_corner_is_not_black() {
        let mut data = vec![0u8; 100 * 100 * 4];
        for pixel in data.as_chunks_mut::<4>().0.iter_mut().take(400) {
            pixel[0] = 250;
            pixel[1] = 250;
            pixel[2] = 250;
            pixel[3] = 255;
        }
        assert!(
            !crate::pipeline::frame_looks_black(&data),
            "a drawn cursor corner must not be reported as a black frame"
        );
    }

    #[test]
    fn an_empty_frame_is_treated_as_black() {
        assert!(crate::pipeline::frame_looks_black(&[]));
    }

    #[test]
    fn log_records_reach_tracing() {
        use std::io::Write;
        use std::sync::{Arc, Mutex};

        #[derive(Clone)]
        struct Buf(Arc<Mutex<Vec<u8>>>);
        impl Write for Buf {
            fn write(&mut self, bytes: &[u8]) -> std::io::Result<usize> {
                self.0
                    .lock()
                    .unwrap_or_else(|p| p.into_inner())
                    .extend_from_slice(bytes);
                Ok(bytes.len())
            }
            fn flush(&mut self) -> std::io::Result<()> {
                Ok(())
            }
        }

        let buf = Arc::new(Mutex::new(Vec::new()));
        let sink = Buf(buf.clone());
        let subscriber = tracing_subscriber::fmt()
            .with_ansi(false)
            .with_writer(move || sink.clone())
            .finish();
        let _ = tracing_log::LogTracer::init();
        tracing::subscriber::with_default(subscriber, || {
            log::error!("wayland backend probe");
        });
        let text =
            String::from_utf8_lossy(&buf.lock().unwrap_or_else(|p| p.into_inner())).into_owned();
        assert!(
            text.contains("wayland backend probe"),
            "log records must reach tracing: {text:?}"
        );
    }

    #[test]
    fn default_config_loads_when_file_absent() {
        let cfg =
            load_or_default_config(Path::new("/tmp/orbiscreen-nonexistent-config.toml")).unwrap();
        assert_eq!(cfg.display.width, 1920);
    }

    fn plan_pm(os_release: &str) -> Option<&'static str> {
        match evdi_fix_plan(os_release, None, None) {
            Some(EvdiFixPlan::Install {
                package_manager, ..
            })
            | Some(EvdiFixPlan::Manual {
                package_manager, ..
            }) => Some(package_manager),
            None => None,
        }
    }

    #[test]
    fn fedora_uses_dnf() {
        let os = "NAME=\"Fedora Linux\"\nID=fedora\nVERSION_ID=\"41\"\n";
        assert_eq!(plan_pm(os), Some("dnf"));
    }

    #[test]
    fn rhel_derivative_uses_dnf_via_id_like() {
        let os = "NAME=\"Rocky Linux\"\nID=\"rocky\"\nID_LIKE=\"rhel centos fedora\"\n";
        assert_eq!(plan_pm(os), Some("dnf"));
    }

    #[test]
    fn ubuntu_uses_apt() {
        let os = "NAME=\"Ubuntu\"\nID=ubuntu\nID_LIKE=debian\n";
        assert_eq!(plan_pm(os), Some("apt"));
    }

    #[test]
    fn debian_derivative_uses_apt_via_id_like() {
        let os = "NAME=\"Linux Mint\"\nID=linuxmint\nID_LIKE=\"ubuntu debian\"\n";
        assert_eq!(plan_pm(os), Some("apt"));
    }

    #[test]
    fn arch_without_repo_or_aur_helper_prints_manual_instructions() {
        let plan = evdi_fix_plan("NAME=\"Arch Linux\"\nID=arch\n", None, None).expect("arch plan");
        match plan {
            EvdiFixPlan::Manual {
                package_manager,
                instructions,
            } => {
                assert_eq!(package_manager, "pacman (AUR)");
                assert!(instructions.contains("evdi-dkms"));
                assert!(instructions.contains("install-evdi-module.sh"));
            }
            other => panic!("expected manual instructions, got {other:?}"),
        }
    }

    #[test]
    fn arch_with_aur_helper_installs_evdi_dkms() {
        let os = "NAME=\"CachyOS\"\nID=cachyos\nID_LIKE=arch\n";
        let plan = evdi_fix_plan(os, Some("yay"), None).expect("cachyos plan");
        match plan {
            EvdiFixPlan::Install {
                package_manager,
                install_cmd,
            } => {
                assert_eq!(package_manager, "aur");
                assert_eq!(install_cmd.first().map(String::as_str), Some("yay"));
                assert!(install_cmd.contains(&"evdi-dkms".to_string()));
                assert!(!install_cmd.iter().any(|c| c == "pacman" || c == "sudo"));
            }
            other => panic!("expected an AUR install plan, got {other:?}"),
        }
    }

    #[test]
    fn arch_with_repo_package_uses_pacman() {
        let plan = evdi_fix_plan("ID=arch\n", None, Some("evdi-dkms")).expect("arch plan");
        match plan {
            EvdiFixPlan::Install {
                package_manager,
                install_cmd,
            } => {
                assert_eq!(package_manager, "pacman");
                assert!(install_cmd.contains(&"evdi-dkms".to_string()));
                assert!(install_cmd.contains(&"sudo".to_string()));
            }
            other => panic!("expected a pacman install plan, got {other:?}"),
        }
    }

    #[test]
    fn cachyos_is_detected_as_arch_family() {
        assert!(is_arch_family("ID=cachyos\nID_LIKE=arch\n"));
        assert!(is_arch_family("ID=arch\n"));
        assert!(!is_arch_family("ID=fedora\n"));
    }

    #[test]
    fn aur_helper_is_found_in_path() {
        use std::os::unix::fs::PermissionsExt as _;
        let unique = std::time::SystemTime::now()
            .duration_since(std::time::UNIX_EPOCH)
            .unwrap_or_default()
            .as_nanos();
        let dir = std::env::temp_dir().join(format!("orbi-aur-{unique}"));
        std::fs::create_dir_all(&dir).unwrap();
        let helper = dir.join("paru");
        std::fs::write(&helper, "#!/bin/sh\n").unwrap();
        std::fs::set_permissions(&helper, std::fs::Permissions::from_mode(0o755)).unwrap();
        let path = std::ffi::OsString::from(dir.clone());
        assert_eq!(aur_helper_in_path(&path), Some("paru"));
        std::fs::remove_dir_all(&dir).ok();
    }

    #[test]
    fn opensuse_uses_zypper() {
        let os =
            "NAME=\"openSUSE Tumbleweed\"\nID=\"opensuse-tumbleweed\"\nID_LIKE=\"opensuse suse\"\n";
        assert_eq!(plan_pm(os), Some("zypper"));
    }

    #[test]
    fn unknown_distro_has_no_plan() {
        let os = "NAME=\"Gentoo\"\nID=gentoo\n";
        assert_eq!(plan_pm(os), None);
    }

    #[test]
    fn empty_os_release_has_no_plan() {
        assert_eq!(plan_pm(""), None);
    }

    #[test]
    fn fedora_plan_installs_evdi_package() {
        let plan = evdi_fix_plan("ID=fedora\n", None, None).expect("fedora plan");
        match plan {
            EvdiFixPlan::Install { install_cmd, .. } => {
                assert!(install_cmd.contains(&"evdi".to_string()));
                assert!(install_cmd.iter().any(|c| c == "sudo"));
            }
            other => panic!("expected an install plan, got {other:?}"),
        }
    }

    #[test]
    fn apt_plan_installs_evdi_dkms_with_headers() {
        let plan = evdi_fix_plan("ID=ubuntu\n", None, None).expect("apt plan");
        match plan {
            EvdiFixPlan::Install { install_cmd, .. } => {
                assert!(install_cmd.contains(&"evdi-dkms".to_string()));
                assert!(install_cmd.contains(&"linux-headers-generic".to_string()));
            }
            other => panic!("expected an install plan, got {other:?}"),
        }
    }

    #[cfg(unix)]
    #[test]
    fn token_permissions_are_tightened() {
        use std::os::unix::fs::PermissionsExt as _;
        let dir = std::env::temp_dir().join(format!(
            "orbiscreen-token-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap_or_default()
                .as_nanos()
        ));
        let file = dir.join("token");
        std::fs::create_dir_all(&dir).unwrap();
        std::fs::write(&file, "x".repeat(32)).unwrap();
        std::fs::set_permissions(&dir, std::fs::Permissions::from_mode(0o755)).unwrap();
        std::fs::set_permissions(&file, std::fs::Permissions::from_mode(0o644)).unwrap();
        super::secure_token_permissions(&file);
        assert_eq!(
            std::fs::metadata(&dir).unwrap().permissions().mode() & 0o777,
            0o700
        );
        assert_eq!(
            std::fs::metadata(&file).unwrap().permissions().mode() & 0o777,
            0o600
        );
        let _ = std::fs::remove_dir_all(&dir);
    }

    #[test]
    fn version_flag_is_parsed() {
        let cli = Cli::try_parse_from(["orbiscreen", "-V"]).unwrap();
        assert!(cli.version);
        let cli = Cli::try_parse_from(["orbiscreen", "--version"]).unwrap();
        assert!(cli.version);
    }

    #[test]
    fn version_subcommand_is_parsed() {
        let cli = Cli::try_parse_from(["orbiscreen", "version"]).unwrap();
        assert!(matches!(
            cli.command,
            Some(Command::Version { json: false })
        ));
        let cli = Cli::try_parse_from(["orbiscreen", "version", "--json"]).unwrap();
        assert!(matches!(cli.command, Some(Command::Version { json: true })));
    }

    #[test]
    fn pair_subcommand_is_parsed() {
        let cli = Cli::try_parse_from(["orbiscreen", "pair"]).unwrap();
        assert!(matches!(cli.command, Some(Command::Pair { action: None })));
        let cli = Cli::try_parse_from(["orbiscreen", "pair", "list"]).unwrap();
        assert!(matches!(
            cli.command,
            Some(Command::Pair {
                action: Some(PairAction::List)
            })
        ));
        let cli = Cli::try_parse_from(["orbiscreen", "pair", "approve"]).unwrap();
        assert!(matches!(
            cli.command,
            Some(Command::Pair {
                action: Some(PairAction::Approve { id: None })
            })
        ));
        let cli = Cli::try_parse_from(["orbiscreen", "pair", "approve", "req-42"]).unwrap();
        match cli.command {
            Some(Command::Pair {
                action: Some(PairAction::Approve { id }),
            }) => assert_eq!(id.as_deref(), Some("req-42")),
            other => panic!("unexpected command: {other:?}"),
        }
        let cli = Cli::try_parse_from(["orbiscreen", "pair", "deny", "req-42"]).unwrap();
        match cli.command {
            Some(Command::Pair {
                action: Some(PairAction::Deny { id }),
            }) => assert_eq!(id.as_deref(), Some("req-42")),
            other => panic!("unexpected command: {other:?}"),
        }
        let cli = Cli::try_parse_from(["orbiscreen", "pair", "revoke", "client-7"]).unwrap();
        match cli.command {
            Some(Command::Pair {
                action: Some(PairAction::Revoke { client_id }),
            }) => assert_eq!(client_id, "client-7"),
            other => panic!("unexpected command: {other:?}"),
        }
    }
}
