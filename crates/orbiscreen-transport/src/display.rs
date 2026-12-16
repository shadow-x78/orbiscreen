use serde::{Deserialize, Serialize};
use tokio::sync::{mpsc, oneshot};

use orbiscreen_core::profiles::{DisplayProfile, DisplayProfileDraft};

use super::{H264Packet, IncomingInput};

#[derive(Debug, Clone, Default)]
pub struct DisplayInfo {
    pub id: String,
    pub name: String,
    pub connector: String,
    pub width: u32,
    pub height: u32,
    pub encoder: String,
    pub profile_id: Option<String>,
    pub profile_name: Option<String>,
    pub profile_mode: Option<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq, Eq)]
pub struct PhysicalOutputInfo {
    pub name: String,
    pub uuid: Option<String>,
    pub x: i32,
    pub y: i32,
    pub width: u32,
    pub height: u32,
    pub refresh_hz: Option<u32>,
    pub priority: Option<u32>,
    pub primary: bool,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq, Eq)]
pub struct ActiveProfileState {
    pub session_id: String,
    pub device_key: String,
    pub profile_id: Option<String>,
    pub profile_name: Option<String>,
    pub profile_mode: Option<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize, PartialEq)]
pub struct ProfileCatalog {
    pub supported: bool,
    pub topology_fingerprint: String,
    pub profiles: Vec<DisplayProfile>,
    pub physical_outputs: Vec<PhysicalOutputInfo>,
    pub active: Vec<ActiveProfileState>,
}

#[allow(missing_debug_implementations)]
pub struct AttachedDisplay {
    pub info: DisplayInfo,
    pub video: tokio::sync::broadcast::Receiver<H264Packet>,
}

#[allow(missing_debug_implementations)]
pub enum DisplayCommand {
    Acquire {
        name: String,
        key: Option<String>,
        owner_id: Option<String>,
        width: u32,
        height: u32,
        bitrate_kbps: Option<u32>,
        refresh_hz: Option<u32>,
        profile_id: Option<String>,
        reply: oneshot::Sender<Result<DisplayInfo, String>>,
    },
    Release {
        id: String,
    },
    Attach {
        id: Option<String>,
        key: Option<String>,
        reply: oneshot::Sender<Result<AttachedDisplay, String>>,
    },
    Detach {
        id: String,
    },
    Idr {
        id: String,
    },
    Resize {
        id: String,
        width: u32,
        height: u32,
        refresh_hz: Option<u32>,
        reply: oneshot::Sender<Result<DisplayInfo, String>>,
    },
    Lookup {
        id: Option<String>,
        reply: oneshot::Sender<Option<DisplayInfo>>,
    },
    List {
        reply: oneshot::Sender<Vec<DisplayInfo>>,
    },
    Input {
        id: Option<String>,
        event: IncomingInput,
    },
    SetDefaults {
        width: u32,
        height: u32,
        refresh_hz: u32,
    },
    Profiles {
        session: Option<String>,
        device_key: Option<String>,
        reply: oneshot::Sender<Result<ProfileCatalog, String>>,
    },
    CreateProfile {
        draft: DisplayProfileDraft,
        reply: oneshot::Sender<Result<DisplayProfile, String>>,
    },
    UpdateProfile {
        profile: DisplayProfile,
        reply: oneshot::Sender<Result<DisplayProfile, String>>,
    },
    DeleteProfile {
        id: String,
        reply: oneshot::Sender<Result<(), String>>,
    },
    ApplyProfile {
        session: Option<String>,
        key: Option<String>,
        profile_id: Option<String>,
        reply: oneshot::Sender<Result<DisplayInfo, String>>,
    },
    SaveCurrentProfile {
        session: Option<String>,
        key: Option<String>,
        name: String,
        auto_apply: bool,
        reply: oneshot::Sender<Result<DisplayProfile, String>>,
    },
    Shutdown {
        reply: oneshot::Sender<()>,
    },
}

#[derive(Clone, Debug)]
pub struct DisplayCtl {
    tx: mpsc::Sender<DisplayCommand>,
}

impl DisplayCtl {
    pub fn new(tx: mpsc::Sender<DisplayCommand>) -> Self {
        Self { tx }
    }

    pub async fn set_defaults(&self, width: u32, height: u32, refresh_hz: u32) {
        let _ = self
            .tx
            .send(DisplayCommand::SetDefaults {
                width,
                height,
                refresh_hz,
            })
            .await;
    }

    pub async fn acquire_with_bitrate(
        &self,
        name: String,
        key: Option<String>,
        width: u32,
        height: u32,
        bitrate_kbps: Option<u32>,
        refresh_hz: Option<u32>,
    ) -> Result<DisplayInfo, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Acquire {
                name,
                key,
                owner_id: None,
                width,
                height,
                bitrate_kbps,
                refresh_hz,
                profile_id: None,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    #[allow(clippy::too_many_arguments)]
    pub async fn acquire_with_profile(
        &self,
        name: String,
        key: Option<String>,
        owner_id: Option<String>,
        width: u32,
        height: u32,
        bitrate_kbps: Option<u32>,
        refresh_hz: Option<u32>,
        profile_id: Option<String>,
    ) -> Result<DisplayInfo, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Acquire {
                name,
                key,
                owner_id,
                width,
                height,
                bitrate_kbps,
                refresh_hz,
                profile_id,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn profiles(
        &self,
        session: Option<String>,
        device_key: Option<String>,
    ) -> Result<ProfileCatalog, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Profiles {
                session,
                device_key,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn create_profile(
        &self,
        draft: DisplayProfileDraft,
    ) -> Result<DisplayProfile, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::CreateProfile { draft, reply })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn update_profile(&self, profile: DisplayProfile) -> Result<DisplayProfile, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::UpdateProfile { profile, reply })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn delete_profile(&self, id: &str) -> Result<(), String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::DeleteProfile {
                id: id.to_string(),
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn apply_profile(
        &self,
        session: Option<String>,
        key: Option<String>,
        profile_id: Option<String>,
    ) -> Result<DisplayInfo, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::ApplyProfile {
                session,
                key,
                profile_id,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn save_current_profile(
        &self,
        session: Option<String>,
        key: Option<String>,
        name: String,
        auto_apply: bool,
    ) -> Result<DisplayProfile, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::SaveCurrentProfile {
                session,
                key,
                name,
                auto_apply,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn release(&self, id: &str) {
        let _ = self
            .tx
            .send(DisplayCommand::Release { id: id.to_string() })
            .await;
    }

    pub async fn attach(
        &self,
        id: Option<String>,
        key: Option<String>,
    ) -> Result<AttachedDisplay, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Attach { id, key, reply })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn detach(&self, id: &str) {
        let _ = self
            .tx
            .send(DisplayCommand::Detach { id: id.to_string() })
            .await;
    }

    pub async fn idr(&self, id: &str) {
        let _ = self
            .tx
            .send(DisplayCommand::Idr { id: id.to_string() })
            .await;
    }

    pub async fn resize(
        &self,
        id: &str,
        width: u32,
        height: u32,
        refresh_hz: Option<u32>,
    ) -> Result<DisplayInfo, String> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Resize {
                id: id.to_string(),
                width,
                height,
                refresh_hz,
                reply,
            })
            .await
            .map_err(|_| "display hub stopped".to_string())?;
        rx.await.map_err(|_| "display hub stopped".to_string())?
    }

    pub async fn lookup(&self, id: Option<String>) -> Option<DisplayInfo> {
        let (reply, rx) = oneshot::channel();
        self.tx
            .send(DisplayCommand::Lookup { id, reply })
            .await
            .ok()?;
        rx.await.ok().flatten()
    }

    pub async fn list(&self) -> Vec<DisplayInfo> {
        let (reply, rx) = oneshot::channel();
        if self.tx.send(DisplayCommand::List { reply }).await.is_err() {
            return Vec::new();
        }
        rx.await.unwrap_or_default()
    }

    pub async fn input(&self, id: Option<String>, event: IncomingInput) {
        let _ = self.tx.send(DisplayCommand::Input { id, event }).await;
    }

    pub async fn shutdown(&self) {
        let (reply, rx) = oneshot::channel();
        if self
            .tx
            .send(DisplayCommand::Shutdown { reply })
            .await
            .is_ok()
        {
            let _ = rx.await;
        }
    }
}
