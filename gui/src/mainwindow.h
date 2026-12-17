// Orbiscreen - Qt main window (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QImage>
#include <QString>
#include <QWidget>

#include "i18n.h"
#include "moremenu.h"
#include "report.h"
#include "theme.h"
#include "uikit.h"

class QAction;
class QCloseEvent;
class QEvent;
class QLabel;
class QResizeEvent;
class ConnectPage;
class DisplayPage;
class DoctorPage;
class DaemonClient;
class TrayIcon;
class TitleBar;
class WindowSurface;
class UpdateBarWidget;
class StatusBarWidget;
class HeaderBar;

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;
    void changeEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void buildUi();
    void createActions();
    void createMoreMenu();
    void openMoreMenu();
    QList<MoreMenuItem> buildMoreMenuItems();
    void applyWindowMode(bool recreate);
    void setUseSystemFrame(bool enabled);
    void setControlsOnLeft(bool enabled);
    void createStatusBar();
    void connectSignals();
    void retranslate();
    void syncHeaderAction();
    void applyState();
    void updateWindowChrome();
    void showToast(const QString &message, Theme::Tone tone = Theme::Tone::Accent);
    QString stateText() const;
    QString stateKey() const;
    void toggleService();
    void restartService();
    void applyResolution(int width, int height, int fps);
    void applyAutostart(bool enabled);
    void scan();
    void fix();
    void openUrl(const QString &url);
    void openUsb();
    void openNewScreen();
    void handleStatus(const DaemonStatus &status);
    void handleQr(const QImage &image);
    void handleActionFinished(const QString &message);
    void handleActionFailed(const QString &error);
    void handleDoctorReady(const DoctorReport &report);
    void handleDoctorFailed(const QString &error);
    void setLanguage(Lang lang);
    void quitApplication();
    void showFromTray();
    void showAbout();
    void checkForUpdates();
    void handleUpdate(const QString &current, const QString &latest, const QString &url,
                      bool available);
    void refreshUpdateBanner();

    DaemonClient *m_client = nullptr;
    TrayIcon *m_tray = nullptr;
    ConnectPage *m_connect = nullptr;
    DisplayPage *m_display = nullptr;
    DoctorPage *m_doctor = nullptr;
    WindowSurface *m_surface = nullptr;
    TitleBar *m_titleBar = nullptr;
    HeaderBar *m_headerBar = nullptr;
    UpdateBarWidget *m_updateBar = nullptr;
    QWidget *m_updateWrap = nullptr;
    StatusBarWidget *m_statusBar = nullptr;
    UiKit::PageStack *m_stack = nullptr;
    UiKit::NavTabs *m_nav = nullptr;

    QAction *m_startStop = nullptr;
    QAction *m_restart = nullptr;
    QAction *m_refresh = nullptr;
    QAction *m_quit = nullptr;
    QAction *m_about = nullptr;
    QAction *m_checkUpdates = nullptr;
    QAction *m_openDashboard = nullptr;
    QAction *m_viewConnect = nullptr;
    QAction *m_viewDisplay = nullptr;
    QAction *m_viewDoctor = nullptr;
    QAction *m_langEn = nullptr;
    QAction *m_langAr = nullptr;

    MoreMenuOverlay *m_moreMenu = nullptr;

    UiKit::LogoWidget *m_appIcon = nullptr;
    QLabel *m_appTitle = nullptr;
    QLabel *m_appTagline = nullptr;
    QLabel *m_resolutionLabel = nullptr;
    QLabel *m_portsLabel = nullptr;
    QLabel *m_clientsLabel = nullptr;
    UiKit::StatusPill *m_statusPill = nullptr;
    UiKit::OrbiButton *m_headerAction = nullptr;
    UiKit::OrbiButton *m_menuButton = nullptr;
    UiKit::ToastHost *m_toast = nullptr;
    UiKit::AboutDialog *m_aboutDialog = nullptr;

    DaemonStatus m_status;
    DoctorReport m_doctorReport;
    bool m_hasDoctor = false;
    bool m_autostart = false;
    bool m_quitting = false;
    bool m_trayNotice = false;
    bool m_maximized = false;
    bool m_useSystemFrame = false;
    bool m_controlsOnLeft = false;
    QString m_url;
    QString m_qrUrl;
    QString m_updateVersion;
    QString m_updateUrl;
    QImage m_qr;
    int m_lastHeaderActionKey = -1;
};
