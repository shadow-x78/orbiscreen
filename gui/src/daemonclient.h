// Orbiscreen - Qt GUI daemon client (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QByteArray>
#include <QImage>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <functional>

#include "report.h"

class QDBusServiceWatcher;
class QTimer;

class DaemonClient : public QObject {
    Q_OBJECT

public:
    explicit DaemonClient(QObject *parent = nullptr);

    void refreshStatus();
    void startService();
    void stopService();
    void restartService();
    void setResolution(int width, int height, int fps);
    void runDoctor();
    void runDoctorFix();
    void renderQr(const QString &text);
    void refreshScreens();
    void refreshPairings();
    void approvePairing(const QString &requestId);
    void denyPairing(const QString &requestId);
    void revokePairing(const QString &clientId);
    void closeScreen(const QString &screenId);
    void refreshProfiles();
    void applyProfile(const QString &sessionId, const QString &profileId);
    void saveCurrentProfile(const QString &sessionId, const QString &name, bool autoApply);
    void createProfile(const QString &json);
    void updateProfile(const QString &json);
    void deleteProfile(const QString &profileId);
    void checkForUpdates();

    static QString token();
    static QString sessionUrl(const DaemonStatus &status, const QString &token);
    static QString usbUrl(const DaemonStatus &status, const QString &token);
    static bool isAutostartEnabled();
    static bool setAutostart(bool enabled, QString *error = nullptr);
    static bool openUrl(const QString &url, QString *error = nullptr);
    static bool isDaemonUnavailableError(const QString &message);

signals:
    void statusReady(const DaemonStatus &status);
    void statusFailed(const QString &error);
    void actionFinished(const QString &message);
    void actionFailed(const QString &error);
    void doctorReady(const DoctorReport &report);
    void doctorFailed(const QString &error);
    void qrReady(const QImage &image);
    void screensReady(const QByteArray &payload);
    void screensFailed(const QString &error);
    void pairingsReady(const QByteArray &payload);
    void pairingsFailed(const QString &error);
    void profilesReady(const QByteArray &payload);
    void profileActionFinished(const QString &message);
    void profileActionFailed(const QString &error);
    void updateReady(const QString &current, const QString &latest, const QString &url,
                     bool available);

private:
    bool daemonRegistered() const;
    void refreshAll();
    void waitForDaemon(bool present, int timeoutMs,
                       const std::function<void(bool)> &done, int elapsedMs = 0);
    void startDetachedFallback();
    void fallbackStatus();
    void stopImpl(const std::function<void(bool, const QString &)> &done);
    void runProcess(
        const QString &program, const QStringList &arguments,
        const std::function<void(bool, const QByteArray &, const QString &)> &done);
    static QString configDir();
    static QStringList detectLocalIps();
    void runAction(const QString &method, const QVariantList &arguments,
                   const QString &successMessage);
    void runProfileAction(const QString &method, const QVariantList &arguments,
                          const QString &successMessage);

    QDBusServiceWatcher *m_watcher = nullptr;
    QTimer *m_pollTimer = nullptr;
    quint64 m_statusSequence = 0;
};
