#include "pages/connectpage.h"

#include "i18n.h"
#include "qrview.h"
#include "theme.h"
#include "uikit.h"

#include <QClipboard>
#include <QFontMetrics>
#include <QFrame>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QHideEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLayoutItem>
#include <QLineEdit>
#include <QPushButton>
#include <QShowEvent>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

QString t(const char *key)
{
    return I18n::instance().t(QString::fromLatin1(key));
}

int measureColumn(int characters)
{
    const QFontMetrics metrics(Theme::font(Theme::FontRole::Body));
    return metrics.horizontalAdvance(QStringLiteral("0")) * characters;
}

void clearRows(QVBoxLayout *layout)
{
    while (QLayoutItem *item = layout->takeAt(0)) {
        delete item->widget();
        delete item;
    }
}

}

ConnectPage::ConnectPage(QWidget *parent)
    : QWidget(parent)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto *scroll = new UiKit::PageScroll(this);
    QVBoxLayout *layout = scroll->contentLayout();

    m_statusCard = UiKit::card(Theme::Glyph::Monitor, t("statusTitle"));
    m_headline = UiKit::headline(QString(), true);
    m_subtitle = UiKit::label(QString(), QStringLiteral("Muted"), true);
    m_subtitle->setMaximumWidth(measureColumn(64));
    m_statusCard->body()->addWidget(m_headline);
    m_statusCard->body()->addWidget(m_subtitle);
    auto *stats = new QHBoxLayout;
    stats->setSpacing(Theme::Spacing::md);
    m_resolution = UiKit::statTile(t("resolution"), Theme::Glyph::Monitor);
    m_encoder = UiKit::statTile(t("encoder"), Theme::Glyph::Chip);
    m_devices = UiKit::statTile(t("devices"), Theme::Glyph::Phone);
    stats->addWidget(m_resolution.frame, 1);
    stats->addWidget(m_encoder.frame, 1);
    stats->addWidget(m_devices.frame, 1);
    m_statusCard->body()->addSpacing(Theme::Spacing::xs);
    m_statusCard->body()->addLayout(stats);

    m_wifiCard = UiKit::card(Theme::Glyph::Wifi, t("modeWifi"));
    auto *wifiRow = new QHBoxLayout;
    wifiRow->setSpacing(Theme::Spacing::xl);
    m_qr = new QrView(m_wifiCard);
    m_qr->setFixedSize(Theme::Metrics::qrTileSize, Theme::Metrics::qrTileSize);
    wifiRow->addWidget(m_qr, 0, Qt::AlignTop);

    auto *wifiText = new QVBoxLayout;
    wifiText->setContentsMargins(0, 0, 0, 0);
    wifiText->setSpacing(Theme::Spacing::md);
    m_wifiPrompt = UiKit::label(t("qrPrompt"), QStringLiteral("Muted"), true);
    m_wifiPrompt->setMaximumWidth(measureColumn(48));
    m_url = new QLineEdit(m_wifiCard);
    m_url->setReadOnly(true);
    m_url->setCursorPosition(0);
    m_url->setClearButtonEnabled(false);
    m_url->setMinimumWidth(240);
    m_url->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_copy = UiKit::iconButton(Theme::Glyph::Copy, t("copy"), 18);
    auto *urlRow = new QHBoxLayout;
    urlRow->setSpacing(Theme::Spacing::sm);
    urlRow->addWidget(m_url, 1);
    urlRow->addWidget(m_copy, 0, Qt::AlignVCenter);
    m_open = UiKit::button(t("open"), Theme::Glyph::ExternalLink, QStringLiteral("primary"));
    auto *wifiActions = new QHBoxLayout;
    wifiActions->setSpacing(Theme::Spacing::sm);
    wifiActions->addWidget(m_open);
    wifiActions->addStretch(1);
    wifiText->addWidget(m_wifiPrompt);
    wifiText->addLayout(urlRow);
    wifiText->addStretch(1);
    wifiText->addLayout(wifiActions);
    wifiRow->addLayout(wifiText, 1);
    wifiRow->setAlignment(wifiText, Qt::AlignTop);
    m_wifiCard->body()->addLayout(wifiRow);

    m_usbCard = UiKit::card(Theme::Glyph::Usb, t("usbTitle"));
    auto *usbRow = new QHBoxLayout;
    usbRow->setSpacing(Theme::Spacing::lg);
    auto *usbText = new QVBoxLayout;
    usbText->setSpacing(Theme::Spacing::xs);
    m_usbState = UiKit::label(QString(), QStringLiteral("Value"));
    m_usbDesc = UiKit::label(t("usbDesc"), QStringLiteral("Muted"), true);
    m_usbDesc->setMaximumWidth(measureColumn(64));
    m_usbDevices = UiKit::label(QString(), QStringLiteral("Muted"), true);
    usbText->addWidget(m_usbState);
    usbText->addWidget(m_usbDesc);
    usbText->addWidget(m_usbDevices);
    usbRow->addLayout(usbText, 1);
    m_openUsb = UiKit::button(t("btnOpenUsb"), Theme::Glyph::Usb);
    usbRow->addWidget(m_openUsb, 0, Qt::AlignVCenter);
    m_usbCard->body()->addLayout(usbRow);

    m_screensCard = UiKit::card(Theme::Glyph::Monitor, t("screensTitle"));
    m_screensHint = UiKit::label(t("screensHint"), QStringLiteral("Muted"), true);
    m_screensHint->setMaximumWidth(measureColumn(64));
    m_screensCard->body()->addWidget(m_screensHint);
    m_screensList = new QVBoxLayout;
    m_screensList->setSpacing(Theme::Spacing::sm);
    m_screensCard->body()->addLayout(m_screensList);
    auto *screenActions = new QHBoxLayout;
    screenActions->setSpacing(Theme::Spacing::sm);
    m_newScreen = UiKit::button(t("newScreen"), Theme::Glyph::ExternalLink,
                                QStringLiteral("primary"));
    m_refreshScreens = UiKit::button(t("refresh"), Theme::Glyph::Refresh,
                                     QStringLiteral("ghost"));
    screenActions->addWidget(m_newScreen);
    screenActions->addWidget(m_refreshScreens);
    screenActions->addStretch(1);
    m_screensCard->body()->addLayout(screenActions);

    m_pairingCard = UiKit::card(Theme::Glyph::Login, t("pairingTitle"));
    m_pairingHint = UiKit::label(t("pairingHint"), QStringLiteral("Muted"), true);
    m_pairingHint->setMaximumWidth(measureColumn(64));
    m_pairingCard->body()->addWidget(m_pairingHint);
    m_pairingList = new QVBoxLayout;
    m_pairingList->setSpacing(Theme::Spacing::sm);
    m_pairingCard->body()->addLayout(m_pairingList);
    auto *pairingActions = new QHBoxLayout;
    pairingActions->setSpacing(Theme::Spacing::sm);
    m_refreshPairings = UiKit::button(t("refresh"), Theme::Glyph::Refresh,
                                      QStringLiteral("ghost"));
    pairingActions->addWidget(m_refreshPairings);
    pairingActions->addStretch(1);
    m_pairingCard->body()->addLayout(pairingActions);

    m_guideCard = UiKit::card(Theme::Glyph::Info, t("gettingStarted"));
    m_guideCard->setBodySpacing(Theme::Spacing::md);
    const char *guideKeys[3] = {"guide1", "guide2", "guide3"};
    for (int index = 0; index < 3; ++index) {
        auto *row = new QHBoxLayout;
        row->setSpacing(Theme::Spacing::md);
        row->addWidget(UiKit::stepBadge(QString::number(index + 1), m_guideCard), 0,
                       Qt::AlignTop);
        m_guide[index] = UiKit::label(t(guideKeys[index]), QString(), true);
        row->addWidget(m_guide[index], 1);
        m_guideCard->body()->addLayout(row);
    }

    layout->addWidget(m_statusCard);
    layout->addWidget(m_wifiCard);
    layout->addWidget(m_usbCard);
    layout->addWidget(m_screensCard);
    layout->addWidget(m_pairingCard);
    layout->addWidget(m_guideCard);
    layout->addStretch(1);
    outer->addWidget(scroll);

    connect(m_copy, &QToolButton::clicked, this, [this]() {
        QGuiApplication::clipboard()->setText(m_url->text());
        m_copy->setIcon(Theme::glyph(Theme::Glyph::CheckMark, Theme::colors().success));
        m_copy->setToolTip(t("copied"));
        QTimer::singleShot(1500, this, [this]() {
            m_copy->setIcon(Theme::glyph(Theme::Glyph::Copy));
            m_copy->setToolTip(t("copy"));
        });
    });
    connect(m_open, &QPushButton::clicked, this,
            [this]() { emit openRequested(m_url->text()); });
    connect(m_openUsb, &QPushButton::clicked, this,
            [this]() { emit openUsbRequested(); });
    connect(m_newScreen, &QPushButton::clicked, this,
            &ConnectPage::newScreenRequested);
    connect(m_refreshScreens, &QPushButton::clicked, this,
            &ConnectPage::screensRefreshRequested);
    connect(m_refreshPairings, &QPushButton::clicked, this,
            &ConnectPage::pairingsRefreshRequested);

    m_refreshTimer = new QTimer(this);
    m_refreshTimer->setInterval(5000);
    connect(m_refreshTimer, &QTimer::timeout, this, [this]() {
        emit screensRefreshRequested();
        emit pairingsRefreshRequested();
    });

    retranslate();
}

void ConnectPage::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    m_refreshTimer->start();
    emit screensRefreshRequested();
    emit pairingsRefreshRequested();
}

void ConnectPage::hideEvent(QHideEvent *event)
{
    m_refreshTimer->stop();
    QWidget::hideEvent(event);
}

void ConnectPage::setScreens(const QByteArray &payload)
{
    m_screensJson = payload;
    renderScreens();
}

void ConnectPage::setPairings(const QByteArray &payload)
{
    m_pairingsJson = payload;
    renderPairings();
}

void ConnectPage::renderScreens()
{
    clearRows(m_screensList);
    QJsonParseError error{};
    const QJsonDocument document = QJsonDocument::fromJson(m_screensJson, &error);
    const QJsonArray screens = error.error == QJsonParseError::NoError
                                   ? document.object().value(QStringLiteral("screens")).toArray()
                                   : QJsonArray();
    if (screens.isEmpty()) {
        m_screensList->addWidget(UiKit::label(t("noScreens"), QStringLiteral("Muted"), true));
        return;
    }
    for (const QJsonValue &value : screens) {
        const QJsonObject screen = value.toObject();
        const QString id = screen.value(QStringLiteral("id")).toString();
        const QString name = screen.value(QStringLiteral("name")).toString(id);
        const QString connector = screen.value(QStringLiteral("connector")).toString();
        QString detail = QStringLiteral("%1 × %2")
                             .arg(screen.value(QStringLiteral("width")).toInt())
                             .arg(screen.value(QStringLiteral("height")).toInt());
        if (!connector.isEmpty()) detail += QStringLiteral(" · %1").arg(connector);

        auto *row = new QWidget;
        auto *line = new QHBoxLayout(row);
        line->setContentsMargins(0, 0, 0, 0);
        line->setSpacing(Theme::Spacing::sm);
        auto *text = new QVBoxLayout;
        text->setContentsMargins(0, 0, 0, 0);
        text->setSpacing(2);
        text->addWidget(UiKit::label(name, QStringLiteral("Value"), true));
        text->addWidget(UiKit::label(detail, QStringLiteral("Muted")));
        line->addLayout(text, 1);
        auto *close = UiKit::button(t("screenClose"), Theme::Glyph::Stop,
                                    QStringLiteral("ghost"));
        connect(close, &QPushButton::clicked, this, [this, id]() {
            if (!id.isEmpty()) emit closeScreenRequested(id);
        });
        line->addWidget(close, 0, Qt::AlignVCenter);
        m_screensList->addWidget(row);
    }
}

void ConnectPage::renderPairings()
{
    clearRows(m_pairingList);
    QJsonParseError error{};
    const QJsonDocument document = QJsonDocument::fromJson(m_pairingsJson, &error);
    const QJsonObject root = error.error == QJsonParseError::NoError ? document.object()
                                                                    : QJsonObject();
    const QJsonArray requests = root.value(QStringLiteral("requests")).toArray();
    const QJsonArray clients = root.value(QStringLiteral("clients")).toArray();
    if (requests.isEmpty() && clients.isEmpty()) {
        m_pairingList->addWidget(
            UiKit::label(t("noPairingActivity"), QStringLiteral("Muted"), true));
        return;
    }

    if (!requests.isEmpty()) {
        m_pairingList->addWidget(UiKit::label(t("pairingRequests"), QStringLiteral("Caption")));
        for (const QJsonValue &value : requests) {
            const QJsonObject request = value.toObject();
            const QString id = request.value(QStringLiteral("request_id")).toString();
            QString label = request.value(QStringLiteral("label")).toString();
            if (label.isEmpty()) label = request.value(QStringLiteral("name")).toString();
            if (label.isEmpty()) label = id;
            const QString peer = request.value(QStringLiteral("peer")).toString();
            const bool approved = request.value(QStringLiteral("approved")).toBool();

            auto *row = new QWidget;
            auto *line = new QHBoxLayout(row);
            line->setContentsMargins(0, 0, 0, 0);
            line->setSpacing(Theme::Spacing::sm);
            auto *text = new QVBoxLayout;
            text->setContentsMargins(0, 0, 0, 0);
            text->setSpacing(2);
            text->addWidget(UiKit::label(label, QStringLiteral("Value"), true));
            if (!peer.isEmpty()) {
                text->addWidget(UiKit::label(peer, QStringLiteral("Muted"), true));
            }
            if (approved) {
                text->addWidget(
                    UiKit::label(t("pairingApprovedWaiting"), QStringLiteral("Muted"), true));
            }
            line->addLayout(text, 1);
            if (!id.isEmpty() && !approved) {
                auto *approve = UiKit::button(t("approve"), QStringLiteral("primary"));
                auto *deny = UiKit::button(t("deny"), QStringLiteral("danger"));
                connect(approve, &QPushButton::clicked, this, [this, id]() {
                    emit approvePairingRequested(id);
                });
                connect(deny, &QPushButton::clicked, this, [this, id]() {
                    emit denyPairingRequested(id);
                });
                line->addWidget(approve, 0, Qt::AlignVCenter);
                line->addWidget(deny, 0, Qt::AlignVCenter);
            }
            m_pairingList->addWidget(row);
        }
    }

    if (!clients.isEmpty()) {
        m_pairingList->addWidget(UiKit::label(t("pairedDevices"), QStringLiteral("Caption")));
        for (const QJsonValue &value : clients) {
            const QJsonObject client = value.toObject();
            const QString id = client.value(QStringLiteral("client_id")).toString();
            QString label = client.value(QStringLiteral("label")).toString();
            if (label.isEmpty()) label = id;
            const QString status = client.value(QStringLiteral("status")).toString();

            auto *row = new QWidget;
            auto *line = new QHBoxLayout(row);
            line->setContentsMargins(0, 0, 0, 0);
            line->setSpacing(Theme::Spacing::sm);
            auto *text = new QVBoxLayout;
            text->setContentsMargins(0, 0, 0, 0);
            text->setSpacing(2);
            text->addWidget(UiKit::label(label, QStringLiteral("Value"), true));
            if (!status.isEmpty()) {
                text->addWidget(UiKit::label(status, QStringLiteral("Muted"), true));
            }
            line->addLayout(text, 1);
            if (!id.isEmpty()) {
                auto *revoke = UiKit::button(t("revoke"), QStringLiteral("danger"));
                connect(revoke, &QPushButton::clicked, this, [this, id]() {
                    emit revokePairingRequested(id);
                });
                line->addWidget(revoke, 0, Qt::AlignVCenter);
            }
            m_pairingList->addWidget(row);
        }
    }
}

void ConnectPage::update(const DaemonStatus &status, const QImage &qr, const QString &url)
{
    const StatusReport &report = status.report;

    QString headline;
    QString subtitle;
    if (!report.running) {
        headline = t("statusOfflineHeadline");
        subtitle = t("statusOfflineSubtitle");
    } else if (report.activeClients > 0) {
        headline = t("statusStreamingHeadline");
        subtitle = t("statusStreamingSubtitle");
    } else {
        headline = t("statusReadyHeadline");
        subtitle = t("statusReadySubtitle");
    }
    m_headline->setText(headline);
    m_subtitle->setText(subtitle);

    m_resolution.value->setText(QStringLiteral("%1 × %2 @ %3 Hz")
                                    .arg(report.displayWidth)
                                    .arg(report.displayHeight)
                                    .arg(report.displayFps));
    m_encoder.value->setText(report.encoder.isEmpty() ? QStringLiteral("-") : report.encoder);
    m_devices.value->setText(report.activeClients == 0
                                 ? t("noDevices")
                                 : report.activeClients == 1
                                       ? t("deviceConnected")
                                       : I18n::instance().format(
                                             QStringLiteral("devicesConnected"),
                                             report.activeClients));

    m_url->setText(url);
    m_url->setCursorPosition(0);
    setQr(qr);

    const QStringList devices = report.usbConnectedDevices;
    const QString deviceText = devices.join(QStringLiteral(", "));
    if (report.usbAoaReady) {
        m_usbState->setText(t("usbReady"));
        m_usbDevices->setText(deviceText.isEmpty()
                                  ? QString()
                                  : QStringLiteral("%1 (%2)").arg(deviceText, t("connected")));
    } else if (report.usbDevices > 0 || !deviceText.isEmpty()) {
        m_usbState->setText(t("connected"));
        m_usbDevices->setText(deviceText.isEmpty() ? t("usbReady") : deviceText);
    } else {
        m_usbState->setText(t("usbWaiting"));
        m_usbDevices->setText(QString());
    }
}

void ConnectPage::setQr(const QImage &qr)
{
    if (qr.isNull()) {
        m_qr->clear();
        return;
    }
    m_qr->setMatrix(qr);
}

void ConnectPage::retranslate()
{
    m_statusCard->setTitle(t("statusTitle"));
    m_wifiCard->setTitle(t("modeWifi"));
    m_usbCard->setTitle(t("usbTitle"));
    m_screensCard->setTitle(t("screensTitle"));
    m_pairingCard->setTitle(t("pairingTitle"));
    m_guideCard->setTitle(t("gettingStarted"));
    m_resolution.caption->setText(t("resolution"));
    m_encoder.caption->setText(t("encoder"));
    m_devices.caption->setText(t("devices"));
    m_wifiPrompt->setText(t("qrPrompt"));
    m_usbDesc->setText(t("usbDesc"));
    const char *guideKeys[3] = {"guide1", "guide2", "guide3"};
    for (int index = 0; index < 3; ++index) {
        m_guide[index]->setText(t(guideKeys[index]));
    }
    m_copy->setToolTip(t("copy"));
    m_open->setText(t("open"));
    m_openUsb->setText(t("btnOpenUsb"));
    m_screensHint->setText(t("screensHint"));
    m_pairingHint->setText(t("pairingHint"));
    m_newScreen->setText(t("newScreen"));
    m_refreshScreens->setText(t("refresh"));
    m_refreshPairings->setText(t("refresh"));
    renderScreens();
    renderPairings();
}
