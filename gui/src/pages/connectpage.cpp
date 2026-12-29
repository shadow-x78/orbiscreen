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
#include <QShowEvent>
#include <QTimer>
#include <QVBoxLayout>

namespace {

QFrame *insetRow(QWidget *parent)
{
    auto *row = new QFrame(parent);
    row->setObjectName(QStringLiteral("InsetRow"));
    row->setFrameShape(QFrame::NoFrame);
    row->setAttribute(Qt::WA_StyledBackground, true);
    row->setStyleSheet(QStringLiteral(
        "QFrame#InsetRow { background: %1; border: 1px solid %2; border-radius: 14px; }")
        .arg(Theme::colors().surfaceAlt.name(), Theme::colors().border.name()));
    return row;
}

QLabel *dotWidget(QWidget *parent)
{
    auto *dot = new QLabel(parent);
    dot->setFixedSize(8, 8);
    return dot;
}

void setDotColor(QLabel *dot, const QColor &color)
{
    if (!dot) return;
    dot->setStyleSheet(QStringLiteral("background: %1; border-radius: 4px; border: none;")
                           .arg(color.name()));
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
    layout->setSpacing(Theme::Metrics::cardGap);

    m_header = new UiKit::PageHeader(scroll);
    m_resolutionMetric = m_header->addMetric(trKey("resolution"));
    m_encoderMetric = m_header->addMetric(trKey("encoder"));
    m_devicesMetric = m_header->addMetric(trKey("devices"));
    layout->addWidget(m_header);

    auto *grid = new UiKit::ResponsiveColumns(2, scroll);
    grid->setGap(Theme::Metrics::gridGap);

    auto *leftColumn = new QWidget(grid);
    auto *leftLayout = new QVBoxLayout(leftColumn);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(12);

    auto *rightColumn = new QWidget(grid);
    auto *rightLayout = new QVBoxLayout(rightColumn);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(16);

    m_wifiCard = UiKit::card(Theme::Glyph::Wifi, trKey("modeWifi"), leftColumn);
    m_wifiCard->setIconTone(Theme::Tone::Accent);
    m_wifiCard->setSpacing(14);
    m_wifiCard->setMinimumHeight(240);
    auto *wifiRow = new QHBoxLayout;
    wifiRow->setContentsMargins(0, 0, 0, 0);
    wifiRow->setSpacing(20);
    m_qr = new QrView(m_wifiCard);
    wifiRow->addWidget(m_qr, 0, Qt::AlignTop);

    auto *wifiText = new QVBoxLayout;
    wifiText->setContentsMargins(0, 0, 0, 0);
    wifiText->setSpacing(12);
    m_wifiPrompt = UiKit::label(trKey("qrPrompt"), QStringLiteral("BodyStrong"), true);
    m_wifiPrompt->setFont(Theme::font(Theme::FontRole::Prompt));
    wifiText->addWidget(m_wifiPrompt);

    m_url = new QLineEdit(m_wifiCard);
    m_url->setReadOnly(true);
    m_url->setCursorPosition(0);
    m_url->setClearButtonEnabled(false);
    m_url->setFont(Theme::mono(11));
    m_url->setMinimumWidth(160);
    m_url->setFixedHeight(Theme::Metrics::controlHeight);
    m_url->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_copy = new UiKit::OrbiButton(QString(), Theme::Glyph::Copy, QStringLiteral("ghost"));
    m_copy->setToolTip(trKey("copy"));
    m_copy->setAccessibleName(trKey("copy"));
    auto *urlRow = new QHBoxLayout;
    urlRow->setContentsMargins(0, 0, 0, 0);
    urlRow->setSpacing(8);
    urlRow->addWidget(m_url, 1);
    urlRow->addWidget(m_copy, 0, Qt::AlignVCenter);
    wifiText->addLayout(urlRow);

    m_open = UiKit::button(trKey("open"), Theme::Glyph::ExternalLink, QStringLiteral("primary"));
    auto *wifiActions = new QHBoxLayout;
    wifiActions->setContentsMargins(0, 0, 0, 0);
    wifiActions->setSpacing(8);
    wifiActions->addWidget(m_open);
    wifiActions->addStretch(1);
    wifiText->addStretch(1);
    wifiText->addLayout(wifiActions);
    wifiRow->addLayout(wifiText, 1);
    m_wifiCard->body()->addLayout(wifiRow);
    leftLayout->addWidget(m_wifiCard);

    m_screensCard = UiKit::card(Theme::Glyph::Monitor, trKey("screensTitle"), leftColumn);
    m_screensCard->setMinimumHeight(156);
    m_newScreen = UiKit::button(trKey("newScreen"), Theme::Glyph::ExternalLink,
                                QStringLiteral("primary"));
    m_refreshScreens = UiKit::button(trKey("refresh"), Theme::Glyph::Refresh,
                                     QStringLiteral("ghost"));
    m_screensCard->addHeaderWidget(m_newScreen);
    m_screensCard->addHeaderWidget(m_refreshScreens);
    m_screensHint = UiKit::label(trKey("screensHint"), QStringLiteral("Small"), true);
    m_screensCard->body()->addWidget(m_screensHint);
    m_screensList = new QVBoxLayout;
    m_screensList->setContentsMargins(0, 0, 0, 0);
    m_screensList->setSpacing(8);
    m_screensCard->body()->addLayout(m_screensList);
    leftLayout->addWidget(m_screensCard);
    leftLayout->addStretch(1);

    m_usbCard = UiKit::card(Theme::Glyph::Usb, trKey("usbTitle"), rightColumn);
    m_usbCard->setIconTone(Theme::Tone::Success);
    m_usbCard->setMinimumHeight(210);
    auto *usbStateRow = new QHBoxLayout;
    usbStateRow->setContentsMargins(0, 0, 0, 0);
    usbStateRow->setSpacing(8);
    m_usbDot = dotWidget(m_usbCard);
    m_usbState = UiKit::label(QString(), QStringLiteral("Value"));
    m_usbState->setFont(Theme::font(Theme::FontRole::Label));
    usbStateRow->addWidget(m_usbDot, 0, Qt::AlignVCenter);
    usbStateRow->addWidget(m_usbState, 1, Qt::AlignVCenter);
    m_usbCard->body()->addLayout(usbStateRow);
    m_usbDesc = UiKit::label(trKey("usbDesc"), QStringLiteral("Muted"), true);
    m_usbCard->body()->addWidget(m_usbDesc);
    m_usbDevices = UiKit::label(QString(), QStringLiteral("Small"), true);
    m_usbCard->body()->addWidget(m_usbDevices);
    auto *usbActions = new QHBoxLayout;
    usbActions->setContentsMargins(0, 0, 0, 0);
    m_openUsb = UiKit::button(trKey("btnOpenUsb"), Theme::Glyph::Usb);
    usbActions->addWidget(m_openUsb);
    usbActions->addStretch(1);
    m_usbCard->body()->addLayout(usbActions);
    rightLayout->addWidget(m_usbCard);

    m_pairingCard = UiKit::card(Theme::Glyph::Login, trKey("pairingTitle"), rightColumn);
    m_pairingCard->setMinimumHeight(108);
    m_refreshPairings = UiKit::button(trKey("refresh"), Theme::Glyph::Refresh,
                                      QStringLiteral("ghost"));
    m_pairingCard->addHeaderWidget(m_refreshPairings);
    m_pairingList = new QVBoxLayout;
    m_pairingList->setContentsMargins(0, 0, 0, 0);
    m_pairingList->setSpacing(8);
    m_pairingCard->body()->addLayout(m_pairingList);
    rightLayout->addWidget(m_pairingCard);
    rightLayout->addStretch(1);

    grid->addWidget(leftColumn, 604);
    grid->addWidget(rightColumn, 372);
    layout->addWidget(grid);

    m_guideCard = UiKit::card(Theme::Glyph::Guide, trKey("gettingStarted"), scroll);
    m_guideCard->setIconTone(Theme::Tone::Accent);
    m_guideCard->setPadding(16);
    m_guideCard->setFixedHeight(70);
    m_guideCard->setSpacing(16);
    m_guideCard->setHeaderStretch(false);
    m_guideCard->body()->setSpacing(0);
    m_guideCard->addHeaderWidget(UiKit::separator(true));
    const char *guideKeys[3] = {"guide1", "guide2", "guide3"};
    for (int index = 0; index < 3; ++index) {
        auto *step = new QWidget(m_guideCard);
        step->setMinimumHeight(28);
        step->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        auto *stepLayout = new QHBoxLayout(step);
        stepLayout->setContentsMargins(0, 0, 0, 0);
        stepLayout->setSpacing(8);
        auto *badge = UiKit::stepBadge(QString::number(index + 1), step);
        auto *text = UiKit::label(trKey(guideKeys[index]), QString(), false);
        text->setProperty("themeFont", int(Theme::FontRole::BodySmall));
        text->setFont(Theme::font(Theme::FontRole::BodySmall));
        m_guide[index] = text;
        stepLayout->addWidget(badge, 0, Qt::AlignVCenter);
        stepLayout->addWidget(text, 1, Qt::AlignVCenter);
        m_guideCard->addHeaderWidget(step, 1);
    }
    layout->addWidget(m_guideCard);
    layout->addStretch(1);
    outer->addWidget(scroll);

    connect(m_copy, &QAbstractButton::clicked, this, [this]() {
        const QString value = m_url->text();
        QGuiApplication::clipboard()->setText(value);
        m_copy->setGlyph(Theme::Glyph::CheckMark);
        m_copy->setToolTip(trKey("copied"));
        QTimer::singleShot(1500, this, [this]() {
            m_copy->setGlyph(Theme::Glyph::Copy);
            m_copy->setToolTip(trKey("copy"));
        });
    });
    connect(m_open, &QAbstractButton::clicked, this,
            [this]() { emit openRequested(m_url->text()); });
    connect(m_openUsb, &QAbstractButton::clicked, this, &ConnectPage::openUsbRequested);
    connect(m_newScreen, &QAbstractButton::clicked, this, &ConnectPage::newScreenRequested);
    connect(m_refreshScreens, &QAbstractButton::clicked, this, [this]() {
        m_refreshScreens->setBusy(true);
        emit screensRefreshRequested();
    });
    connect(m_refreshPairings, &QAbstractButton::clicked, this, [this]() {
        m_refreshPairings->setBusy(true);
        emit pairingsRefreshRequested();
    });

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
    if (!m_daemonRunning) return;
    m_refreshTimer->start();
    emit screensRefreshRequested();
    emit pairingsRefreshRequested();
}

void ConnectPage::hideEvent(QHideEvent *event)
{
    m_refreshTimer->stop();
    QWidget::hideEvent(event);
}

void ConnectPage::setDaemonRunning(bool running)
{
    if (m_daemonRunning == running) return;
    m_daemonRunning = running;
    if (!running) {
        m_refreshTimer->stop();
        clearScreensBusy();
        clearPairingsBusy();
    } else if (isVisible()) {
        m_refreshTimer->start();
    }
}

void ConnectPage::clearScreensBusy()
{
    if (m_refreshScreens) m_refreshScreens->setBusy(false);
}

void ConnectPage::clearPairingsBusy()
{
    if (m_refreshPairings) m_refreshPairings->setBusy(false);
}

void ConnectPage::setScreens(const QByteArray &payload)
{
    m_refreshScreens->setBusy(false);
    if (m_hasRenderedScreens && payload == m_renderedScreens) {
        m_screensJson = payload;
        return;
    }
    m_screensJson = payload;
    renderScreens();
}

void ConnectPage::setPairings(const QByteArray &payload)
{
    m_refreshPairings->setBusy(false);
    if (m_hasRenderedPairings && payload == m_renderedPairings) {
        m_pairingsJson = payload;
        return;
    }
    m_pairingsJson = payload;
    renderPairings();
}

void ConnectPage::setUsbTone(Theme::Tone tone)
{
    const Theme::ToneColors colors = Theme::tone(tone);
    setDotColor(qobject_cast<QLabel *>(m_usbDot), colors.base);
}

void ConnectPage::renderScreens()
{
    UiKit::clearLayout(m_screensList);
    QJsonParseError error{};
    const QJsonDocument document = QJsonDocument::fromJson(m_screensJson, &error);
    const QJsonArray screens = error.error == QJsonParseError::NoError
                                   ? document.object().value(QStringLiteral("screens")).toArray()
                                   : QJsonArray();
    m_hasRenderedScreens = true;
    m_renderedScreens = m_screensJson;
    if (screens.isEmpty()) {
        auto *empty = UiKit::label(trKey("noScreens"), QStringLiteral("Muted"), true);
        m_screensList->addWidget(empty);
        m_screensCard->updateGeometry();
        return;
    }
    int rowIndex = 0;
    for (const QJsonValue &value : screens) {
        const QJsonObject screen = value.toObject();
        const QString id = screen.value(QStringLiteral("id")).toString();
        const QString name = screen.value(QStringLiteral("name")).toString(id);
        const QString connector = screen.value(QStringLiteral("connector")).toString();
        QStringList detailParts;
        if (m_refreshHz > 0) detailParts << QStringLiteral("%1 Hz").arg(m_refreshHz);
        if (!m_desktopName.isEmpty()) detailParts << m_desktopName;
        const QString profileName =
            screen.value(QStringLiteral("profile_name")).toString();
        if (!profileName.isEmpty()) detailParts << profileName;
        const int width = screen.value(QStringLiteral("width")).toInt();
        const int height = screen.value(QStringLiteral("height")).toInt();
        const bool hasSize = width > 0 && height > 0;
        const QString sizeText =
            hasSize ? QStringLiteral("%1 × %2").arg(width).arg(height) : QString();
        QString detail = detailParts.join(QStringLiteral(" · "));
        if (detail.isEmpty() && !connector.isEmpty()) {
            detail = connector;
        }

        auto *row = insetRow(m_screensCard);
        auto *line = new QHBoxLayout(row);
        line->setContentsMargins(12, 10, 12, 10);
        line->setSpacing(12);
        const bool phone = name.contains(QStringLiteral("phone"), Qt::CaseInsensitive)
            || name.contains(QStringLiteral("android"), Qt::CaseInsensitive);
        auto *icon = new UiKit::IconTile(phone ? Theme::Glyph::Phone : Theme::Glyph::Monitor,
                                         Theme::Tone::Accent, Theme::Metrics::iconTileSize, row);
        line->addWidget(icon, 0, Qt::AlignVCenter);
        auto *text = new QVBoxLayout;
        text->setContentsMargins(0, 0, 0, 0);
        text->setSpacing(1);
        const QString titleText =
            hasSize ? QStringLiteral("%1 · %2").arg(name, sizeText) : name;
        auto *title = UiKit::label(titleText, QStringLiteral("BodyStrong"), true);
        title->setFont(Theme::font(Theme::FontRole::Label));
        auto *subtitle = UiKit::label(detail, QStringLiteral("Small"));
        subtitle->setProperty("themeFont", int(Theme::FontRole::Mono));
        subtitle->setFont(Theme::mono(11));
        text->addWidget(title);
        subtitle->setVisible(!detail.isEmpty());
        text->addWidget(subtitle);
        line->addLayout(text, 1);
        auto *close = UiKit::button(trKey("screenClose"), QStringLiteral("ghost"));
        connect(close, &QAbstractButton::clicked, this, [this, id]() {
            if (!id.isEmpty()) emit closeScreenRequested(id);
        });
        line->addWidget(close, 0, Qt::AlignVCenter);
        m_screensList->addWidget(row);
        UiKit::revealWidget(row, rowIndex * 30, 180);
        ++rowIndex;
    }
    m_screensCard->updateGeometry();
}

void ConnectPage::renderPairings()
{
    UiKit::clearLayout(m_pairingList);
    QJsonParseError error{};
    const QJsonDocument document = QJsonDocument::fromJson(m_pairingsJson, &error);
    const QJsonObject root = error.error == QJsonParseError::NoError ? document.object()
                                                                    : QJsonObject();
    const QJsonArray requests = root.value(QStringLiteral("requests")).toArray();
    const QJsonArray clients = root.value(QStringLiteral("clients")).toArray();
    m_hasRenderedPairings = true;
    m_renderedPairings = m_pairingsJson;
    if (requests.isEmpty() && clients.isEmpty()) {
        m_pairingList->addWidget(
            UiKit::label(trKey("noPairingActivity"), QStringLiteral("Muted"), true));
        m_pairingCard->updateGeometry();
        return;
    }

    if (!requests.isEmpty()) {
        auto *caption = UiKit::label(trKey("pairingRequests"), QStringLiteral("Caption"));
        caption->setFont(Theme::font(Theme::FontRole::Caption));
        m_pairingList->addWidget(caption);
        for (const QJsonValue &value : requests) {
            const QJsonObject request = value.toObject();
            const QString id = request.value(QStringLiteral("request_id")).toString();
            QString label = request.value(QStringLiteral("label")).toString();
            if (label.isEmpty()) label = request.value(QStringLiteral("name")).toString();
            if (label.isEmpty()) label = id;
            const QString peer = request.value(QStringLiteral("peer")).toString();
            const bool approved = request.value(QStringLiteral("approved")).toBool();

            auto *row = insetRow(m_pairingCard);
            auto *line = new QHBoxLayout(row);
            line->setContentsMargins(12, 10, 12, 10);
            line->setSpacing(10);
            auto *icon = new UiKit::IconTile(approved ? Theme::Glyph::CheckMark
                                                      : Theme::Glyph::Phone,
                                             approved ? Theme::Tone::Success
                                                      : Theme::Tone::Accent,
                                             Theme::Metrics::iconTileSize, row);
            line->addWidget(icon, 0, Qt::AlignVCenter);
            auto *text = new QVBoxLayout;
            text->setContentsMargins(0, 0, 0, 0);
            text->setSpacing(1);
            auto *title = UiKit::label(label, QStringLiteral("BodyStrong"), true);
            title->setFont(Theme::font(Theme::FontRole::Label));
            text->addWidget(title);
            if (!peer.isEmpty()) {
                auto *subtitle = UiKit::label(peer, QStringLiteral("Small"), true);
                subtitle->setFont(Theme::mono(11));
                text->addWidget(subtitle);
            }
            if (approved) {
                text->addWidget(
                    UiKit::label(trKey("pairingApprovedWaiting"), QStringLiteral("Small"), true));
            }
            line->addLayout(text, 1);
            if (!id.isEmpty() && !approved) {
                auto *approve = UiKit::button(trKey("approve"), QStringLiteral("primary"));
                auto *deny = UiKit::button(trKey("deny"), QStringLiteral("secondary"));
                connect(approve, &QAbstractButton::clicked, this, [this, id]() {
                    emit approvePairingRequested(id);
                });
                connect(deny, &QAbstractButton::clicked, this, [this, id]() {
                    emit denyPairingRequested(id);
                });
                line->addWidget(approve, 0, Qt::AlignVCenter);
                line->addWidget(deny, 0, Qt::AlignVCenter);
            }
            m_pairingList->addWidget(row);
        }
    }

    if (!clients.isEmpty()) {
        auto *caption = UiKit::label(trKey("pairedDevices"), QStringLiteral("Caption"));
        caption->setFont(Theme::font(Theme::FontRole::Caption));
        m_pairingList->addWidget(caption);
        for (const QJsonValue &value : clients) {
            const QJsonObject client = value.toObject();
            const QString id = client.value(QStringLiteral("client_id")).toString();
            QString label = client.value(QStringLiteral("label")).toString();
            if (label.isEmpty()) label = id;
            const QString status = client.value(QStringLiteral("status")).toString();

            auto *row = insetRow(m_pairingCard);
            auto *line = new QHBoxLayout(row);
            line->setContentsMargins(12, 10, 12, 10);
            line->setSpacing(10);
            auto *icon = new UiKit::IconTile(Theme::Glyph::Phone, Theme::Tone::Accent,
                                             Theme::Metrics::iconTileSize, row);
            line->addWidget(icon, 0, Qt::AlignVCenter);
            auto *text = new QVBoxLayout;
            text->setContentsMargins(0, 0, 0, 0);
            text->setSpacing(1);
            auto *title = UiKit::label(label, QStringLiteral("BodyStrong"), true);
            title->setFont(Theme::font(Theme::FontRole::Label));
            text->addWidget(title);
            if (!status.isEmpty()) {
                text->addWidget(UiKit::label(status, QStringLiteral("Small"), true));
            }
            line->addLayout(text, 1);
            if (!id.isEmpty()) {
                auto *revoke = UiKit::button(trKey("revoke"), QStringLiteral("danger"));
                connect(revoke, &QAbstractButton::clicked, this, [this, id]() {
                    emit revokePairingRequested(id);
                });
                line->addWidget(revoke, 0, Qt::AlignVCenter);
            }
            m_pairingList->addWidget(row);
        }
    }
    m_pairingCard->updateGeometry();
}

void ConnectPage::setDesktopName(const QString &desktop)
{
    if (m_desktopName == desktop) return;
    m_desktopName = desktop;
    m_hasRenderedScreens = false;
    renderScreens();
}

void ConnectPage::refreshHeader()
{
    if (!m_hasStatus) return;
    QString headline;
    QString subtitle;
    if (!m_running) {
        headline = trKey("statusOfflineHeadline");
        subtitle = trKey("statusOfflineSubtitle");
    } else if (m_activeClients > 0) {
        headline = trKey("statusStreamingHeadline");
        subtitle = trKey("statusStreamingSubtitle");
    } else {
        headline = trKey("statusReadyHeadline");
        subtitle = trKey("statusReadySubtitle");
    }
    m_header->setTitle(headline);
    m_header->setSubtitle(subtitle);
}

void ConnectPage::update(const DaemonStatus &status, const QImage &qr, const QString &url)
{
    m_hasStatus = true;
    const StatusReport &report = status.report;
    const bool running = report.running;
    m_running = running;
    m_activeClients = report.activeClients;
    if (m_refreshHz != report.displayFps) {
        m_refreshHz = report.displayFps;
        if (!m_screensJson.isEmpty()) {
            m_hasRenderedScreens = false;
            renderScreens();
        }
    }

    refreshHeader();

    m_header->setMetric(m_resolutionMetric,
                        QStringLiteral("%1 × %2 @ %3 Hz")
                            .arg(report.displayWidth)
                            .arg(report.displayHeight)
                            .arg(report.displayFps),
                        Theme::Tone::Accent);
    QString encoder = report.encoder;
    const bool encoderOkay = running && !encoder.isEmpty()
        && encoder.compare(QStringLiteral("unknown"), Qt::CaseInsensitive) != 0
        && encoder.compare(QStringLiteral("none"), Qt::CaseInsensitive) != 0;
    if (!encoderOkay) encoder = QStringLiteral("-");
    m_header->setMetric(m_encoderMetric, encoder,
                        encoderOkay ? Theme::Tone::Success : Theme::Tone::Muted);
    const QString devices = report.activeClients == 0
        ? trKey("noDevices")
        : report.activeClients == 1
              ? trKey("deviceConnected")
              : I18n::instance().format(QStringLiteral("devicesConnected"),
                                        report.activeClients);
    m_header->setMetric(m_devicesMetric, devices,
                        report.activeClients > 0 ? Theme::Tone::Success : Theme::Tone::Muted);

    if (running) {
        m_url->setText(url);
        m_url->setCursorPosition(0);
        m_url->setStyleSheet(QString());
        m_copy->show();
        m_open->show();
        m_qr->setDimmed(false);
    } else {
        m_url->setText(QStringLiteral("-"));
        m_url->setStyleSheet(QStringLiteral("color: %1;").arg(Theme::colors().muted.name()));
        m_copy->hide();
        m_open->hide();
        m_qr->setDimmed(true);
    }
    m_wifiPrompt->setText(running ? trKey("qrPrompt") : trKey("qrPromptStopped"));
    if (!qr.isNull()) {
        m_qr->setMatrix(qr);
    } else if (!running) {
        m_qr->clear();
    }

    const QStringList devicesList = report.usbConnectedDevices;
    const QString deviceText = devicesList.join(QStringLiteral(", "));
    if (report.usbAoaReady) {
        m_usbState->setText(trKey("usbReady"));
        setUsbTone(Theme::Tone::Success);
        m_usbDevices->setText(deviceText.isEmpty()
                                  ? QString()
                                  : QStringLiteral("%1 (%2)").arg(deviceText, trKey("connected")));
    } else if (report.usbDevices > 0 || !deviceText.isEmpty()) {
        m_usbState->setText(trKey("connected"));
        setUsbTone(Theme::Tone::Warning);
        m_usbDevices->setText(deviceText.isEmpty() ? trKey("usbReady") : deviceText);
    } else {
        m_usbState->setText(trKey("usbWaiting"));
        setUsbTone(Theme::Tone::Muted);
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
    m_resolutionMetric.caption->setText(trKey("resolution"));
    m_encoderMetric.caption->setText(trKey("encoder"));
    m_devicesMetric.caption->setText(trKey("devices"));
    m_wifiCard->setTitle(trKey("modeWifi"));
    m_usbCard->setTitle(trKey("usbTitle"));
    m_screensCard->setTitle(trKey("screensTitle"));
    m_pairingCard->setTitle(trKey("pairingTitle"));
    m_guideCard->setTitle(trKey("gettingStarted"));
    m_wifiPrompt->setText(trKey("qrPrompt"));
    m_wifiPrompt->setFont(Theme::font(Theme::FontRole::Prompt));
    m_usbDesc->setText(trKey("usbDesc"));
    m_screensHint->setText(trKey("screensHint"));
    const char *guideKeys[3] = {"guide1", "guide2", "guide3"};
    for (int index = 0; index < 3; ++index) {
        m_guide[index]->setText(trKey(guideKeys[index]));
    }
    m_copy->setToolTip(trKey("copy"));
    m_copy->setAccessibleName(trKey("copy"));
    m_copy->setGlyph(Theme::Glyph::Copy);
    m_open->setText(trKey("open"));
    m_openUsb->setText(trKey("btnOpenUsb"));
    m_newScreen->setText(trKey("newScreen"));
    m_refreshScreens->setText(trKey("refresh"));
    m_refreshPairings->setText(trKey("refresh"));
    m_hasRenderedScreens = false;
    m_hasRenderedPairings = false;
    renderScreens();
    renderPairings();
    refreshHeader();
}
