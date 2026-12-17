use std::sync::{Arc, Mutex};
use std::time::{SystemTime, UNIX_EPOCH};

use serde::{Deserialize, Serialize};

pub const WAKE_DEBOUNCE_MS: u64 = 250;

const REASON_LOCKED: u8 = 1 << 0;
const REASON_IDLE: u8 = 1 << 1;
const REASON_SUSPENDED: u8 = 1 << 2;
const REASON_SCREEN_SAVER: u8 = 1 << 3;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum HostSleepReason {
    Locked,
    Idle,
    Suspended,
    ScreenSaver,
}

impl HostSleepReason {
    fn bit(self) -> u8 {
        match self {
            Self::Locked => REASON_LOCKED,
            Self::Idle => REASON_IDLE,
            Self::Suspended => REASON_SUSPENDED,
            Self::ScreenSaver => REASON_SCREEN_SAVER,
        }
    }

    pub fn as_str(self) -> &'static str {
        match self {
            Self::Locked => "locked",
            Self::Idle => "idle",
            Self::Suspended => "suspended",
            Self::ScreenSaver => "screen_saver",
        }
    }

    pub fn parse(value: &str) -> Option<Self> {
        match value.trim().to_ascii_lowercase().as_str() {
            "locked" | "lock" => Some(Self::Locked),
            "idle" => Some(Self::Idle),
            "suspended" | "suspend" | "sleep" => Some(Self::Suspended),
            "screen_saver" | "screensaver" | "screensaver-active" => Some(Self::ScreenSaver),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct HostActivitySnapshot {
    pub active: bool,
    pub state: String,
    pub updated_at_ms: u64,
    pub since_ms: u64,
}

#[derive(Debug, Default)]
struct Inner {
    reasons: u8,
    last_reason: u8,
    sleep_since_ms: u64,
    updated_at_ms: u64,
    wake_deadline_ms: Option<u64>,
}

#[derive(Debug, Clone, Default)]
pub struct HostActivity {
    inner: Arc<Mutex<Inner>>,
}

fn now_ms() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_millis() as u64)
        .unwrap_or(0)
}

fn highest_reason(reasons: u8, fallback: u8) -> u8 {
    if reasons & REASON_SUSPENDED != 0 {
        REASON_SUSPENDED
    } else if reasons & REASON_LOCKED != 0 {
        REASON_LOCKED
    } else if reasons & REASON_SCREEN_SAVER != 0 {
        REASON_SCREEN_SAVER
    } else if reasons & REASON_IDLE != 0 {
        REASON_IDLE
    } else {
        fallback
    }
}

fn reason_name(bit: u8) -> &'static str {
    match bit {
        REASON_SUSPENDED => "suspended",
        REASON_LOCKED => "locked",
        REASON_SCREEN_SAVER => "screen_saver",
        REASON_IDLE => "idle",
        _ => "active",
    }
}

impl HostActivity {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn set_reason(&self, reason: HostSleepReason, on: bool) {
        let now = now_ms();
        let Ok(mut inner) = self.inner.lock() else {
            return;
        };
        let bit = reason.bit();
        if on {
            inner.reasons |= bit;
            inner.last_reason = bit;
            inner.wake_deadline_ms = None;
            if inner.sleep_since_ms == 0 {
                inner.sleep_since_ms = now;
            }
        } else {
            inner.reasons &= !bit;
            if inner.reasons == 0 {
                inner.wake_deadline_ms = Some(now.saturating_add(WAKE_DEBOUNCE_MS));
            }
        }
        inner.updated_at_ms = now;
    }

    pub fn set_locked(&self, on: bool) {
        self.set_reason(HostSleepReason::Locked, on);
    }

    pub fn set_suspended(&self, on: bool) {
        self.set_reason(HostSleepReason::Suspended, on);
    }

    pub fn set_idle(&self, on: bool) {
        self.set_reason(HostSleepReason::Idle, on);
    }

    pub fn set_screen_saver(&self, on: bool) {
        self.set_reason(HostSleepReason::ScreenSaver, on);
    }

    pub fn snapshot(&self) -> HostActivitySnapshot {
        let now = now_ms();
        let Ok(inner) = self.inner.lock() else {
            return HostActivitySnapshot {
                active: true,
                state: "active".to_string(),
                updated_at_ms: now,
                since_ms: 0,
            };
        };
        if inner.reasons != 0 {
            let state = reason_name(highest_reason(inner.reasons, inner.last_reason));
            return HostActivitySnapshot {
                active: false,
                state: state.to_string(),
                updated_at_ms: inner.updated_at_ms,
                since_ms: inner.sleep_since_ms,
            };
        }
        if let Some(deadline) = inner.wake_deadline_ms {
            if now < deadline {
                let state = reason_name(inner.last_reason);
                return HostActivitySnapshot {
                    active: false,
                    state: if state == "active" { "idle" } else { state }.to_string(),
                    updated_at_ms: inner.updated_at_ms,
                    since_ms: inner.sleep_since_ms,
                };
            }
        }
        HostActivitySnapshot {
            active: true,
            state: "active".to_string(),
            updated_at_ms: inner.updated_at_ms,
            since_ms: inner.sleep_since_ms,
        }
    }

    pub fn is_active(&self) -> bool {
        self.snapshot().active
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn starts_active() {
        let activity = HostActivity::new();
        let snap = activity.snapshot();
        assert!(snap.active);
        assert_eq!(snap.state, "active");
    }

    #[test]
    fn multiple_reasons_prioritize_suspended_then_locked() {
        let activity = HostActivity::new();
        activity.set_idle(true);
        activity.set_locked(true);
        assert_eq!(activity.snapshot().state, "locked");
        activity.set_suspended(true);
        assert_eq!(activity.snapshot().state, "suspended");
        activity.set_suspended(false);
        assert_eq!(activity.snapshot().state, "locked");
        activity.set_locked(false);
        assert_eq!(activity.snapshot().state, "idle");
        assert!(!activity.snapshot().active);
        activity.set_idle(false);
        std::thread::sleep(std::time::Duration::from_millis(WAKE_DEBOUNCE_MS + 30));
        assert!(activity.snapshot().active);
    }

    #[test]
    fn wake_is_debounced_when_all_reasons_clear() {
        let activity = HostActivity::new();
        activity.set_locked(true);
        assert!(!activity.is_active());
        activity.set_locked(false);
        assert!(!activity.is_active());
        std::thread::sleep(std::time::Duration::from_millis(WAKE_DEBOUNCE_MS + 30));
        assert!(activity.is_active());
    }

    #[test]
    fn reason_parse_roundtrip() {
        for reason in [
            HostSleepReason::Locked,
            HostSleepReason::Idle,
            HostSleepReason::Suspended,
            HostSleepReason::ScreenSaver,
        ] {
            assert_eq!(HostSleepReason::parse(reason.as_str()), Some(reason));
        }
        assert_eq!(HostSleepReason::parse("nope"), None);
    }
}
