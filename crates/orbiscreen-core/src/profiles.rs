use std::collections::HashSet;
use std::path::Path;
use std::time::{SystemTime, UNIX_EPOCH};

use serde::{Deserialize, Serialize};

use crate::output::sanitize_client_name;
use crate::paths::atomic_write;
use crate::DisplayConfig;

pub const PROFILE_STORE_VERSION: u32 = 1;
pub const MAX_PROFILE_NAME: usize = 48;

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq, Eq)]
pub struct OutputRef {
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub uuid: Option<String>,
    pub name: String,
}

impl OutputRef {
    pub fn new(name: impl Into<String>, uuid: Option<String>) -> Self {
        Self {
            uuid: uuid.filter(|value| !value.trim().is_empty()),
            name: name.into(),
        }
    }
}

#[derive(Debug, Clone, Copy, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum ProfileMode {
    #[default]
    Extended,
    Mirror,
}

impl ProfileMode {
    pub fn as_str(self) -> &'static str {
        match self {
            Self::Extended => "extended",
            Self::Mirror => "mirror",
        }
    }

    pub fn parse(value: &str) -> Option<Self> {
        match value.trim().to_ascii_lowercase().as_str() {
            "extended" | "virtual" | "independent" => Some(Self::Extended),
            "mirror" | "mirrored" | "clone" | "replica" => Some(Self::Mirror),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, Copy, Default, Serialize, Deserialize, PartialEq, Eq)]
#[serde(rename_all = "snake_case")]
pub enum ProfileRotation {
    #[default]
    None,
    Left,
    Right,
    Inverted,
}

impl ProfileRotation {
    pub fn as_kscreen(self) -> &'static str {
        match self {
            Self::None => "none",
            Self::Left => "left",
            Self::Right => "right",
            Self::Inverted => "inverted",
        }
    }

    pub fn as_str(self) -> &'static str {
        self.as_kscreen()
    }

    pub fn parse(value: &str) -> Option<Self> {
        match value.trim().to_ascii_lowercase().as_str() {
            "none" | "normal" => Some(Self::None),
            "left" | "left90" => Some(Self::Left),
            "right" | "right90" => Some(Self::Right),
            "inverted" | "180" => Some(Self::Inverted),
            _ => None,
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq, Eq)]
pub struct Placement {
    pub reference: OutputRef,
    #[serde(default)]
    pub offset_x: i32,
    #[serde(default)]
    pub offset_y: i32,
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct DisplayProfile {
    pub id: String,
    pub name: String,
    pub device_key: String,
    #[serde(default)]
    pub device_label: String,
    #[serde(default)]
    pub mode: ProfileMode,
    pub width: u32,
    pub height: u32,
    #[serde(default = "default_refresh")]
    pub refresh_hz: u32,
    #[serde(default = "default_scale")]
    pub scale: f64,
    #[serde(default)]
    pub rotation: ProfileRotation,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub placement: Option<Placement>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub mirror_source: Option<OutputRef>,
    #[serde(default)]
    pub topology_fingerprint: String,
    #[serde(default = "default_true")]
    pub auto_apply: bool,
    #[serde(default)]
    pub updated_at: u64,
    #[serde(default)]
    pub last_used: u64,
}

fn default_refresh() -> u32 {
    60
}

fn default_scale() -> f64 {
    1.0
}

fn default_true() -> bool {
    true
}

pub fn now_epoch_secs() -> u64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_secs())
        .unwrap_or(0)
}

#[derive(Debug, Clone, Serialize, Deserialize, PartialEq)]
pub struct DisplayProfileDraft {
    pub name: String,
    pub device_key: String,
    #[serde(default)]
    pub device_label: String,
    #[serde(default)]
    pub mode: ProfileMode,
    #[serde(default)]
    pub width: Option<u32>,
    #[serde(default)]
    pub height: Option<u32>,
    #[serde(default)]
    pub refresh_hz: Option<u32>,
    #[serde(default)]
    pub scale: Option<f64>,
    #[serde(default)]
    pub rotation: Option<ProfileRotation>,
    #[serde(default)]
    pub placement: Option<Placement>,
    #[serde(default)]
    pub mirror_source: Option<OutputRef>,
    #[serde(default = "default_true")]
    pub auto_apply: bool,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub topology_fingerprint: Option<String>,
}

impl DisplayProfile {
    pub fn from_draft(id: String, draft: DisplayProfileDraft) -> Self {
        Self {
            id,
            name: draft.name,
            device_key: draft.device_key,
            device_label: draft.device_label,
            mode: draft.mode,
            width: draft.width.unwrap_or(1920),
            height: draft.height.unwrap_or(1080),
            refresh_hz: draft.refresh_hz.unwrap_or(60),
            scale: draft.scale.unwrap_or(1.0),
            rotation: draft.rotation.unwrap_or_default(),
            placement: draft.placement,
            mirror_source: draft.mirror_source,
            topology_fingerprint: draft.topology_fingerprint.unwrap_or_default(),
            auto_apply: draft.auto_apply,
            updated_at: 0,
            last_used: 0,
        }
    }

    pub fn sanitize(&mut self) {
        self.name = self
            .name
            .trim()
            .chars()
            .filter(|ch| !ch.is_control())
            .take(MAX_PROFILE_NAME)
            .collect::<String>()
            .trim()
            .to_string();
        if self.name.is_empty() {
            self.name = "Profile".to_string();
        }
        self.device_key = self.device_key.trim().to_string();
        self.device_label = self
            .device_label
            .trim()
            .chars()
            .filter(|ch| !ch.is_control())
            .take(64)
            .collect();
        self.width = self
            .width
            .clamp(DisplayConfig::MIN_WIDTH, DisplayConfig::MAX_WIDTH);
        self.height = self
            .height
            .clamp(DisplayConfig::MIN_HEIGHT, DisplayConfig::MAX_HEIGHT);
        self.refresh_hz = self.refresh_hz.clamp(
            DisplayConfig::MIN_REFRESH_RATE_HZ,
            DisplayConfig::MAX_REFRESH_RATE_HZ,
        );
        if !self.scale.is_finite() {
            self.scale = 1.0;
        }
        self.scale = self.scale.clamp(0.5, 4.0);
        if let Some(placement) = self.placement.as_mut() {
            placement.offset_x = placement.offset_x.clamp(-100_000, 100_000);
            placement.offset_y = placement.offset_y.clamp(-100_000, 100_000);
            placement.reference.name = placement.reference.name.trim().to_string();
            placement.reference.uuid = placement
                .reference
                .uuid
                .take()
                .map(|v| v.trim().to_string())
                .filter(|v| !v.is_empty());
        }
        if let Some(source) = self.mirror_source.as_mut() {
            source.name = source.name.trim().to_string();
            source.uuid = source
                .uuid
                .take()
                .map(|v| v.trim().to_string())
                .filter(|v| !v.is_empty());
        }
        if self.mode == ProfileMode::Mirror && self.mirror_source.is_none() {
            self.mirror_source = Some(OutputRef::new("primary", None));
        }
        self.topology_fingerprint = self.topology_fingerprint.trim().to_ascii_lowercase();
    }
}

pub fn normalize_device_key(key: Option<&str>, owner_id: Option<&str>, name: &str) -> String {
    if let Some(key) = key.map(str::trim).filter(|value| !value.is_empty()) {
        return format!("key:{}", sanitize_client_name(key));
    }
    if let Some(owner) = owner_id.map(str::trim).filter(|value| !value.is_empty()) {
        return format!("paired:{}", sanitize_client_name(owner));
    }
    format!("name:{}", sanitize_client_name(name))
}

pub fn topology_fingerprint<'a>(
    outputs: impl IntoIterator<Item = &'a (String, i32, i32, u32, u32, bool)>,
) -> String {
    let mut entries: Vec<String> = outputs
        .into_iter()
        .map(|(id, x, y, w, h, primary)| {
            format!("{id}:{x},{y}:{w}x{h}:{}", if *primary { 1 } else { 0 })
        })
        .collect();
    entries.sort();
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for entry in entries {
        for byte in entry.bytes() {
            hash ^= u64::from(byte);
            hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
        }
        hash ^= 0xff;
        hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
    }
    format!("{hash:016x}")
}

pub fn generate_profile_id(seed: &str) -> String {
    static COUNTER: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(1);
    let nonce = COUNTER.fetch_add(1, std::sync::atomic::Ordering::Relaxed);
    let nanos = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|d| d.as_nanos())
        .unwrap_or(0);
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for byte in seed
        .bytes()
        .chain(std::process::id().to_le_bytes())
        .chain(nanos.to_le_bytes())
        .chain(nonce.to_le_bytes())
    {
        hash ^= u64::from(byte);
        hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
    }
    format!("{hash:016x}")
}

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq)]
pub struct ProfileStore {
    #[serde(default = "default_version")]
    pub version: u32,
    #[serde(default)]
    pub profiles: Vec<DisplayProfile>,
}

fn default_version() -> u32 {
    PROFILE_STORE_VERSION
}

impl ProfileStore {
    pub fn load(path: &Path) -> Result<Self, String> {
        match std::fs::read_to_string(path) {
            Ok(contents) => {
                let mut store: Self = toml::from_str(&contents)
                    .map_err(|e| format!("failed to parse {}: {e}", path.display()))?;
                store.sanitize();
                Ok(store)
            }
            Err(err) if err.kind() == std::io::ErrorKind::NotFound => Ok(Self::default()),
            Err(err) => Err(format!("failed to read {}: {err}", path.display())),
        }
    }

    pub fn save(&self, path: &Path) -> Result<(), String> {
        let pretty = toml::to_string_pretty(self)
            .map_err(|e| format!("failed to serialize profiles: {e}"))?;
        atomic_write(path, pretty.as_bytes(), 0o600)
            .map_err(|e| format!("failed to write {}: {e}", path.display()))
    }

    pub fn sanitize(&mut self) {
        if self.version == 0 {
            self.version = PROFILE_STORE_VERSION;
        }
        let mut seen = HashSet::new();
        self.profiles
            .retain(|profile| !profile.id.is_empty() && seen.insert(profile.id.clone()));
        for profile in &mut self.profiles {
            profile.sanitize();
        }
    }

    pub fn get(&self, id: &str) -> Option<&DisplayProfile> {
        self.profiles.iter().find(|profile| profile.id == id)
    }

    pub fn get_mut(&mut self, id: &str) -> Option<&mut DisplayProfile> {
        self.profiles.iter_mut().find(|profile| profile.id == id)
    }

    pub fn find_by_name(&self, device_key: &str, name: &str) -> Option<&DisplayProfile> {
        self.profiles
            .iter()
            .find(|profile| profile.device_key == device_key && profile.name == name)
    }

    pub fn list_for_device(&self, device_key: &str) -> Vec<&DisplayProfile> {
        self.profiles
            .iter()
            .filter(|profile| profile.device_key == device_key)
            .collect()
    }

    pub fn auto_profile(&self, device_key: &str, topology: &str) -> Option<&DisplayProfile> {
        self.profiles
            .iter()
            .filter(|profile| {
                profile.device_key == device_key
                    && profile.auto_apply
                    && profile.topology_fingerprint == topology
            })
            .max_by_key(|profile| (profile.last_used, profile.updated_at))
    }

    pub fn clear_auto_for(&mut self, device_key: &str, topology: &str, keep_id: &str) {
        for profile in &mut self.profiles {
            if profile.id != keep_id
                && profile.device_key == device_key
                && profile.topology_fingerprint == topology
            {
                profile.auto_apply = false;
            }
        }
    }

    pub fn insert(
        &mut self,
        mut profile: DisplayProfile,
        exclusive_auto: bool,
    ) -> Result<(), String> {
        profile.sanitize();
        if profile.device_key.is_empty() {
            return Err("profile requires a device key".into());
        }
        if self.get(&profile.id).is_some() {
            return Err("profile id already exists".into());
        }
        if exclusive_auto && profile.auto_apply {
            self.clear_auto_for(
                &profile.device_key,
                &profile.topology_fingerprint,
                &profile.id,
            );
        }
        self.profiles.push(profile);
        Ok(())
    }

    pub fn update(
        &mut self,
        mut profile: DisplayProfile,
        exclusive_auto: bool,
    ) -> Result<(), String> {
        profile.sanitize();
        if profile.device_key.is_empty() {
            return Err("profile requires a device key".into());
        }
        let Some(slot) = self.profiles.iter_mut().find(|p| p.id == profile.id) else {
            return Err("unknown profile".into());
        };
        *slot = profile.clone();
        if exclusive_auto && profile.auto_apply {
            self.clear_auto_for(
                &profile.device_key,
                &profile.topology_fingerprint,
                &profile.id,
            );
        }
        Ok(())
    }

    pub fn remove(&mut self, id: &str) -> Option<DisplayProfile> {
        let index = self.profiles.iter().position(|profile| profile.id == id)?;
        Some(self.profiles.remove(index))
    }

    pub fn mark_used(&mut self, id: &str) -> bool {
        if let Some(profile) = self.get_mut(id) {
            profile.last_used = now_epoch_secs();
            return true;
        }
        false
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn draft(device: &str, topology: &str) -> DisplayProfileDraft {
        DisplayProfileDraft {
            name: "Desk".into(),
            device_key: device.into(),
            device_label: "Tablet".into(),
            mode: ProfileMode::Extended,
            width: Some(1920),
            height: Some(1080),
            refresh_hz: Some(60),
            scale: Some(1.0),
            rotation: Some(ProfileRotation::None),
            placement: Some(Placement {
                reference: OutputRef::new("DP-1", Some("uuid-1".into())),
                offset_x: 2560,
                offset_y: 0,
            }),
            mirror_source: None,
            auto_apply: true,
            topology_fingerprint: Some(topology.into()),
        }
    }

    #[test]
    fn store_roundtrip_and_sanitize() {
        let dir = std::env::temp_dir().join(format!("orbiscreen-profiles-{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&dir);
        let path = dir.join("profiles.toml");
        let mut store = ProfileStore::default();
        let mut profile = DisplayProfile::from_draft("p1".into(), draft("key:abcd", "top"));
        profile.width = 1;
        profile.refresh_hz = 9999;
        profile.scale = 99.0;
        store.insert(profile, true).unwrap();
        store.save(&path).unwrap();
        let loaded = ProfileStore::load(&path).unwrap();
        let p = loaded.get("p1").unwrap();
        assert_eq!(p.width, DisplayConfig::MIN_WIDTH);
        assert_eq!(p.refresh_hz, DisplayConfig::MAX_REFRESH_RATE_HZ);
        assert_eq!(p.scale, 4.0);
        let _ = std::fs::remove_dir_all(&dir);
    }

    #[test]
    fn auto_profile_is_unique_per_device_and_topology() {
        let mut store = ProfileStore::default();
        store
            .insert(
                DisplayProfile::from_draft("a".into(), draft("key:one", "top")),
                true,
            )
            .unwrap();
        store
            .insert(
                DisplayProfile::from_draft("b".into(), draft("key:one", "top")),
                true,
            )
            .unwrap();
        assert!(!store.get("a").unwrap().auto_apply);
        assert!(store.get("b").unwrap().auto_apply);
        assert_eq!(store.auto_profile("key:one", "top").unwrap().id, "b");
        assert!(store.auto_profile("key:two", "top").is_none());
    }

    #[test]
    fn topology_fingerprint_is_order_independent_and_ignores_names_sorted() {
        let a = ("DP-1".to_string(), 0, 0, 1920, 1080, true);
        let b = ("HDMI-A-1".to_string(), 1920, 0, 2560, 1440, false);
        let first = topology_fingerprint([&a, &b]);
        let second = topology_fingerprint([&b, &a]);
        assert_eq!(first, second);
        assert_eq!(first.len(), 16);
    }

    #[test]
    fn device_key_prefers_key_then_owner_then_name() {
        assert_eq!(
            normalize_device_key(Some("abcd-1234"), Some("owner"), "Tab"),
            "key:abcd-1234"
        );
        assert_eq!(
            normalize_device_key(None, Some("Owner 1"), "Tab"),
            "paired:Owner-1"
        );
        assert_eq!(normalize_device_key(None, None, "My Tab"), "name:My-Tab");
    }
}
