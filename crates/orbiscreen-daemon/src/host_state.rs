use std::os::unix::fs::MetadataExt;
use std::sync::Arc;
use std::time::Duration;

use futures_util::StreamExt;
use orbiscreen_core::host_state::HostActivity;
use tokio::sync::watch;
use tracing::{debug, info};

const LOGIN1_DEST: &str = "org.freedesktop.login1";
const LOGIN1_PATH: &str = "/org/freedesktop/login1";
const LOGIN1_MANAGER: &str = "org.freedesktop.login1.Manager";
const LOGIN1_SESSION: &str = "org.freedesktop.login1.Session";
const SCREENSAVER_DEST: &str = "org.freedesktop.ScreenSaver";
const SCREENSAVER_PATH: &str = "/org/freedesktop/ScreenSaver";
const SCREENSAVER_IFACE: &str = "org.freedesktop.ScreenSaver";

pub async fn run(activity: Arc<HostActivity>, shutdown: watch::Receiver<bool>) {
    let Ok(conn) = zbus::Connection::session().await else {
        debug!("host sleep watcher: no session bus; clients stay active");
        return;
    };
    let mut handles = Vec::new();

    let conn_sleep = conn.clone();
    let activity_sleep = activity.clone();
    handles.push(tokio::spawn(async move {
        watch_bool_signal(
            conn_sleep,
            LOGIN1_DEST,
            LOGIN1_PATH.to_string(),
            LOGIN1_MANAGER,
            "PrepareForSleep",
            move |sleeping| {
                info!(sleeping, "host sleep watcher: PrepareForSleep");
                activity_sleep.set_suspended(sleeping);
            },
        )
        .await;
    }));

    if let Some(session_path) = login_session_path(&conn).await {
        let session = session_path.to_string();
        {
            let conn_lock = conn.clone();
            let activity_lock = activity.clone();
            let path = session.clone();
            handles.push(tokio::spawn(async move {
                if let Some(locked) = property_bool(
                    conn_lock.clone(),
                    LOGIN1_DEST,
                    &path,
                    LOGIN1_SESSION,
                    "LockedHint",
                )
                .await
                {
                    activity_lock.set_locked(locked);
                }
                watch_unit_signal(
                    conn_lock,
                    LOGIN1_DEST,
                    path,
                    LOGIN1_SESSION,
                    "Lock",
                    move |_| activity_lock.set_locked(true),
                )
                .await;
            }));
            let conn_unlock = conn.clone();
            let activity_unlock = activity.clone();
            let path = session.clone();
            handles.push(tokio::spawn(async move {
                watch_unit_signal(
                    conn_unlock,
                    LOGIN1_DEST,
                    path,
                    LOGIN1_SESSION,
                    "Unlock",
                    move |_| activity_unlock.set_locked(false),
                )
                .await;
            }));
            let conn_idle = conn.clone();
            let activity_idle = activity.clone();
            let path = session.clone();
            handles.push(tokio::spawn(async move {
                if let Some(idle) = property_bool(
                    conn_idle.clone(),
                    LOGIN1_DEST,
                    &path,
                    LOGIN1_SESSION,
                    "IdleHint",
                )
                .await
                {
                    activity_idle.set_idle(idle);
                }
                watch_bool_signal(
                    conn_idle,
                    LOGIN1_DEST,
                    path,
                    LOGIN1_SESSION,
                    "IdleHint",
                    move |idle| activity_idle.set_idle(idle),
                )
                .await;
            }));
        }
    }

    let conn_ss = conn.clone();
    let activity_ss = activity.clone();
    handles.push(tokio::spawn(async move {
        if let Ok(proxy) = zbus::Proxy::new(
            &conn_ss,
            SCREENSAVER_DEST,
            SCREENSAVER_PATH,
            SCREENSAVER_IFACE,
        )
        .await
        {
            if let Ok(active) = proxy.call::<_, _, bool>("GetActive", &()).await {
                activity_ss.set_screen_saver(active);
            }
        }
        watch_bool_signal(
            conn_ss,
            SCREENSAVER_DEST,
            SCREENSAVER_PATH.to_string(),
            SCREENSAVER_IFACE,
            "ActiveChanged",
            move |active| activity_ss.set_screen_saver(active),
        )
        .await;
    }));

    let mut shutdown = shutdown;
    let _ = shutdown.changed().await;
    for handle in handles {
        handle.abort();
    }
}

async fn login_session_path(conn: &zbus::Connection) -> Option<zbus::OwnedObjectPath> {
    let manager = zbus::Proxy::new(conn, LOGIN1_DEST, LOGIN1_PATH, LOGIN1_MANAGER)
        .await
        .ok()?;
    if let Ok(path) = manager
        .call::<_, _, zbus::OwnedObjectPath>("GetSessionByPID", &(std::process::id() as u32))
        .await
    {
        return Some(path);
    }
    let uid = std::fs::metadata("/proc/self").ok()?.uid();
    type SessionRow = (String, u32, String, String, zbus::OwnedObjectPath);
    let sessions: Vec<SessionRow> = manager.call("ListSessions", &()).await.ok()?;
    let mut fallback = None;
    for (_id, session_uid, _user, seat, path) in sessions {
        if session_uid != uid {
            continue;
        }
        fallback = Some(path.clone());
        if !seat.is_empty() {
            return Some(path);
        }
    }
    fallback
}

async fn property_bool(
    conn: zbus::Connection,
    dest: &str,
    path: &str,
    iface: &str,
    property: &str,
) -> Option<bool> {
    let proxy = zbus::Proxy::new(&conn, dest, path, iface).await.ok()?;
    proxy.get_property::<bool>(property).await.ok()
}

async fn watch_bool_signal<F>(
    conn: zbus::Connection,
    dest: &'static str,
    path: String,
    iface: &'static str,
    signal: &'static str,
    mut on_value: F,
) where
    F: FnMut(bool) + Send + 'static,
{
    loop {
        let Ok(proxy) = zbus::Proxy::new(&conn, dest, path.as_str(), iface).await else {
            tokio::time::sleep(Duration::from_secs(1)).await;
            continue;
        };
        let Ok(mut stream) = proxy.receive_signal(signal).await else {
            tokio::time::sleep(Duration::from_millis(500)).await;
            continue;
        };
        while let Some(message) = stream.next().await {
            let value = message.body().deserialize::<bool>().unwrap_or(false);
            on_value(value);
        }
        tokio::time::sleep(Duration::from_millis(500)).await;
    }
}

async fn watch_unit_signal<F>(
    conn: zbus::Connection,
    dest: &'static str,
    path: String,
    iface: &'static str,
    signal: &'static str,
    mut on_signal: F,
) where
    F: FnMut(bool) + Send + 'static,
{
    loop {
        let Ok(proxy) = zbus::Proxy::new(&conn, dest, path.as_str(), iface).await else {
            tokio::time::sleep(Duration::from_secs(1)).await;
            continue;
        };
        let Ok(mut stream) = proxy.receive_signal(signal).await else {
            tokio::time::sleep(Duration::from_millis(500)).await;
            continue;
        };
        while stream.next().await.is_some() {
            on_signal(true);
        }
        tokio::time::sleep(Duration::from_millis(500)).await;
    }
}
