#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash)]
pub enum EncoderKind {
    Auto,
    Nvenc,
    Vaapi,
    X264,
}

impl EncoderKind {
    pub fn parse(s: &str) -> Option<Self> {
        match s.to_ascii_lowercase().as_str() {
            "auto" => Some(Self::Auto),
            "vaapi" => Some(Self::Vaapi),
            "nvenc" => Some(Self::Nvenc),
            "x264" => Some(Self::X264),
            _ => None,
        }
    }

    pub fn as_str(self) -> &'static str {
        match self {
            Self::Auto => "auto",
            Self::Nvenc => "nvenc",
            Self::Vaapi => "vaapi",
            Self::X264 => "x264",
        }
    }

    pub fn gst_element(self) -> &'static str {
        match self {
            Self::Auto => "nvautogpuh264enc",
            other => other.gst_candidates()[0],
        }
    }

    pub fn gst_candidates(self) -> &'static [&'static str] {
        match self {
            Self::Auto => Self::Nvenc.gst_candidates(),
            Self::Nvenc => &["nvautogpuh264enc", "nvcudah264enc", "nvh264enc"],
            Self::Vaapi => &["vah264enc", "vaapih264enc"],
            Self::X264 => &["x264enc"],
        }
    }
}

impl std::fmt::Display for EncoderKind {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(self.as_str())
    }
}
