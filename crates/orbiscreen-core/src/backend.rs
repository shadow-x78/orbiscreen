#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum BackendId {
    Evdi,
    WlrVirtual,
    WlrScreencopy,
    X11,
    Portal,
    KwinVirtual,
}

impl BackendId {
    pub fn as_str(self) -> &'static str {
        match self {
            Self::Evdi => "evdi",
            Self::WlrVirtual => "wlr-virtual",
            Self::WlrScreencopy => "wlr-screencopy",
            Self::X11 => "x11",
            Self::Portal => "wayland-portal",
            Self::KwinVirtual => "kwin-virtual",
        }
    }

    pub fn label(self) -> &'static str {
        match self {
            Self::Evdi => "EVdi",
            Self::WlrVirtual | Self::WlrScreencopy => "wlroots",
            Self::X11 => "X11",
            Self::Portal => "XDG Portal",
            Self::KwinVirtual => "KWin Virtual",
        }
    }

    pub fn parse(value: &str) -> Option<Self> {
        match value.trim().to_ascii_lowercase().as_str() {
            "evdi" => Some(Self::Evdi),
            "wlr-virtual" | "wlroots-virtual" | "wlroots" => Some(Self::WlrVirtual),
            "wlr-screencopy" => Some(Self::WlrScreencopy),
            "x11" | "x11-root" => Some(Self::X11),
            "portal" | "wayland-portal" => Some(Self::Portal),
            "kwin-virtual" | "kwin" => Some(Self::KwinVirtual),
            _ => None,
        }
    }
}

pub fn label(id: &str) -> &'static str {
    BackendId::parse(id)
        .map(BackendId::label)
        .unwrap_or("Virtual")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn every_backend_has_a_stable_id_and_label() {
        for backend in [
            BackendId::Evdi,
            BackendId::WlrVirtual,
            BackendId::WlrScreencopy,
            BackendId::X11,
            BackendId::Portal,
            BackendId::KwinVirtual,
        ] {
            assert_eq!(BackendId::parse(backend.as_str()), Some(backend));
            assert!(!backend.label().is_empty());
        }
    }

    #[test]
    fn legacy_ids_are_aliases() {
        assert_eq!(
            BackendId::parse("wlroots-virtual"),
            Some(BackendId::WlrVirtual)
        );
        assert_eq!(BackendId::parse("x11-root"), Some(BackendId::X11));
        assert_eq!(BackendId::parse("portal"), Some(BackendId::Portal));
        assert_eq!(label("wlr-screencopy"), "wlroots");
    }
}
