// Orbiscreen - Qt Connect page (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QByteArray>
#include <QImage>
#include <QWidget>

#include "report.h"
#include "uikit.h"

class QHideEvent;
class QLabel;
class QLineEdit;
class QShowEvent;
class QTimer;
class QVBoxLayout;
class QrView;

class ConnectPage : public QWidget {
    Q_OBJECT

public:
    explicit ConnectPage(QWidget *parent = nullptr);

    void update(const DaemonStatus &status, const QImage &qr, const QString &url);
    void setQr(const QImage &qr);
    void setScreens(const QByteArray &payload);
    void setPairings(const QByteArray &payload);
    void retranslate();
    void setDesktopName(const QString &desktop);
    void setDaemonRunning(bool running);
    void clearScreensBusy();
    void clearPairingsBusy();

signals:
    void openRequested(const QString &url);
    void openUsbRequested();
    void screensRefreshRequested();
    void pairingsRefreshRequested();
    void newScreenRequested();
    void closeScreenRequested(const QString &screenId);
    void approvePairingRequested(const QString &requestId);
    void denyPairingRequested(const QString &requestId);
    void revokePairingRequested(const QString &clientId);

protected:
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void renderScreens();
    void renderPairings();
    void refreshHeader();
    void setUsbTone(Theme::Tone tone);

    UiKit::PageHeader *m_header = nullptr;
    UiKit::PageHeader::Metric m_resolutionMetric;
    UiKit::PageHeader::Metric m_encoderMetric;
    UiKit::PageHeader::Metric m_devicesMetric;

    UiKit::Card *m_wifiCard = nullptr;
    UiKit::Card *m_usbCard = nullptr;
    UiKit::Card *m_screensCard = nullptr;
    UiKit::Card *m_pairingCard = nullptr;
    UiKit::Card *m_guideCard = nullptr;

    QrView *m_qr = nullptr;
    QLabel *m_wifiPrompt = nullptr;
    QLineEdit *m_url = nullptr;
    UiKit::OrbiButton *m_copy = nullptr;
    UiKit::OrbiButton *m_open = nullptr;

    QWidget *m_usbDot = nullptr;
    QLabel *m_usbState = nullptr;
    QLabel *m_usbDesc = nullptr;
    QLabel *m_usbDevices = nullptr;
    UiKit::OrbiButton *m_openUsb = nullptr;

    QLabel *m_screensHint = nullptr;
    QVBoxLayout *m_screensList = nullptr;
    UiKit::OrbiButton *m_newScreen = nullptr;
    UiKit::OrbiButton *m_refreshScreens = nullptr;

    QVBoxLayout *m_pairingList = nullptr;
    UiKit::OrbiButton *m_refreshPairings = nullptr;

    QLabel *m_guide[3] = {nullptr, nullptr, nullptr};

    QTimer *m_refreshTimer = nullptr;
    QByteArray m_screensJson;
    QByteArray m_pairingsJson;
    QByteArray m_renderedScreens;
    QByteArray m_renderedPairings;
    bool m_hasRenderedScreens = false;
    bool m_hasRenderedPairings = false;
    bool m_hasStatus = false;
    bool m_daemonRunning = false;
    bool m_running = false;
    int m_activeClients = 0;
    QString m_desktopName;
    int m_refreshHz = 0;
};
