use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(default)]
pub struct UsbReport {
    pub devices: Vec<String>,
    pub aoa_ready: bool,
    pub permission_denied: bool,
}

#[derive(Debug, Clone, Copy, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum DisplayBackendKind {
    #[default]
    Unknown,
    NativeKwin,
    NativeWlroots,
    EvdiCompatible,
    EvdiOutdated,
    EvdiMissing,
    EvdiNoDeviceNode,
}

pub fn backend_label(id: &str) -> &'static str {
    crate::backend::label(id)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn display_backend_kind_serializes_as_snake_case() {
        let json = serde_json::to_string(&DisplayBackendKind::NativeKwin).unwrap();
        assert_eq!(json, "\"native_kwin\"");
    }
}
