#include "pages/doctorpage.h"

#include "i18n.h"
#include "theme.h"
#include "uikit.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

namespace {

QFrame *insetPanel(QWidget *parent)
{
    auto *panel = new QFrame(parent);
    panel->setObjectName(QStringLiteral("InsetPanel"));
    panel->setFrameShape(QFrame::NoFrame);
    panel->setAttribute(Qt::WA_StyledBackground, true);
    panel->setStyleSheet(QStringLiteral(
        "QFrame#InsetPanel { background: %1; border: 1px solid %2; border-radius: 14px; }")
        .arg(Theme::colors().surfaceAlt.name(), Theme::colors().border.name()));
    return panel;
}

bool encoderOkay(const QString &encoder)
{
    return !encoder.isEmpty()
        && encoder.compare(QStringLiteral("unknown"), Qt::CaseInsensitive) != 0
        && encoder.compare(QStringLiteral("none"), Qt::CaseInsensitive) != 0;
}

}

DoctorPage::DoctorPage(QWidget *parent)
    : QWidget(parent)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto *scroll = new UiKit::PageScroll(this);
    QVBoxLayout *layout = scroll->contentLayout();
    layout->setSpacing(Theme::Metrics::cardGap);

    m_header = new UiKit::PageHeader(scroll);
    m_passedMetric = m_header->addMetric(trKey("passed"));
    m_warningsMetric = m_header->addMetric(trKey("warnings"));
    layout->addWidget(m_header);

    auto *grid = new UiKit::ResponsiveColumns(2, scroll);
    grid->setGap(Theme::Metrics::gridGap);

    m_resultsCard = UiKit::card(Theme::Glyph::Results, trKey("doctorResults"), grid);
    m_scan = UiKit::button(trKey("scan"), Theme::Glyph::Refresh, QStringLiteral("primary"));
    m_fix = UiKit::button(trKey("autoFix"), Theme::Glyph::CheckMark, QStringLiteral("secondary"));
    m_resultsCard->setSpacing(14);
    m_resultsCard->setMinimumHeight(362);
    m_resultsCard->addHeaderWidget(m_scan);
    m_resultsCard->addHeaderWidget(m_fix);

    m_progress = new UiKit::IndeterminateProgress(m_resultsCard);
    m_progress->hide();
    m_resultsCard->body()->addWidget(m_progress);

    m_emptyPanel = insetPanel(m_resultsCard);
    m_emptyPanel->setMinimumHeight(124);
    auto *emptyLayout = new QVBoxLayout(m_emptyPanel);
    emptyLayout->setContentsMargins(16, 20, 16, 20);
    emptyLayout->setSpacing(8);
    emptyLayout->addStretch(1);
    auto *emptyIcon = new UiKit::IconTile(Theme::Glyph::Doctor, Theme::Tone::Accent, 32,
                                          m_emptyPanel);
    emptyLayout->addWidget(emptyIcon, 0, Qt::AlignHCenter);
    m_empty = UiKit::label(trKey("doctorNoReport"), QStringLiteral("Muted"), true);
    m_empty->setAlignment(Qt::AlignCenter);
    emptyLayout->addWidget(m_empty, 0, Qt::AlignHCenter);
    emptyLayout->addStretch(1);
    m_resultsCard->body()->addWidget(m_emptyPanel);

    m_rowsHost = new QWidget(m_resultsCard);
    auto *rowsLayout = new QVBoxLayout(m_rowsHost);
    rowsLayout->setContentsMargins(0, 0, 0, 0);
    rowsLayout->setSpacing(6);
    const char *rowKeys[6] = {"docCompositor", "docBackend", "docUinput",
                              "docEncoder", "portsTitle", "docUsb"};
    for (int index = 0; index < 6; ++index) {
        auto *row = new QFrame(m_rowsHost);
        row->setFixedHeight(40);
        row->setStyleSheet(QStringLiteral("QFrame { background: %1; border: none; }")
                               .arg(Theme::colors().surfaceAlt.name()));
        auto *line = new QHBoxLayout(row);
        line->setContentsMargins(12, 6, 12, 6);
        line->setSpacing(10);
        m_rowIcons[index] = new UiKit::IconTile(Theme::Glyph::Check, Theme::Tone::Success,
                                                28, row);
        line->addWidget(m_rowIcons[index], 0, Qt::AlignVCenter);
        m_rowTitles[index] = UiKit::label(trKey(rowKeys[index]), QStringLiteral("Small"));
        QFont titleFont = Theme::latinFont(13);
        titleFont.setWeight(QFont::Medium);
        m_rowTitles[index]->setProperty("themeFont", int(Theme::FontRole::BodySmall));
        m_rowTitles[index]->setFont(titleFont);
        line->addWidget(m_rowTitles[index], 0, Qt::AlignVCenter);
        line->addStretch(1);
        m_rowValues[index] = UiKit::label(QString(), QStringLiteral("Value"), false);
        m_rowValues[index]->setProperty("themeFont", int(Theme::FontRole::BodySmall));
        m_rowValues[index]->setAlignment(Qt::AlignTrailing | Qt::AlignVCenter);
        m_rowValues[index]->setFont(Theme::tabular(Theme::latinFont(12)));
        line->addWidget(m_rowValues[index], 1, Qt::AlignVCenter);
        rowsLayout->addWidget(row);
        m_rows.append(row);
    }
    rowsLayout->addStretch(1);
    m_resultsCard->body()->addWidget(m_rowsHost);

    m_notesCard = UiKit::card(Theme::Glyph::Guide, trKey("docTipTitle"), grid);
    m_notesCard->setSpacing(14);
    m_notesCard->setMinimumHeight(148);
    m_notesText = UiKit::label(QString(), QStringLiteral("Muted"), true);
    m_notesText->setFont(Theme::latinFont(13));
    m_notesCard->body()->addWidget(m_notesText);
    m_notesCard->body()->addStretch(1);

    grid->addWidget(m_resultsCard, 41);
    grid->addWidget(m_notesCard, 20);
    layout->addWidget(grid);
    layout->addStretch(1);
    outer->addWidget(scroll);

    connect(m_scan, &QAbstractButton::clicked, this, &DoctorPage::scanRequested);
    connect(m_fix, &QAbstractButton::clicked, this, &DoctorPage::fixRequested);

    retranslate();
    applyReport();
    refreshHeader();
}

void DoctorPage::setRow(int index, const QString &kind, const QString &value)
{
    if (index < 0 || index >= 6) return;
    m_rowKinds[index] = kind;
    Theme::Tone tone = Theme::Tone::Success;
    Theme::Glyph glyph = Theme::Glyph::CheckMark;
    if (kind == QStringLiteral("warn")) {
        tone = Theme::Tone::Warning;
        glyph = Theme::Glyph::Warning;
    } else if (kind == QStringLiteral("bad")) {
        tone = Theme::Tone::Danger;
        glyph = Theme::Glyph::Error;
    }
    if (m_rowIcons[index]) {
        m_rowIcons[index]->setTone(tone);
        m_rowIcons[index]->setGlyph(glyph);
    }
    if (m_rowValues[index]) {
        m_rowValues[index]->setText(value);
    }
}

QString DoctorPage::notesText() const
{
    if (!m_hasReport) return trKey("doctorNoReport");
    QStringList lines;
    lines.append(trKey("docTipDesc"));
    if (!m_report.backendHealthy()) lines.append(trKey("noteBackend"));
    if (!m_report.uinputWritable) lines.append(trKey("noteUinput"));
    if (!encoderOkay(m_status.report.encoder)) lines.append(trKey("noteEncoder"));
    if (m_report.usb.permissionDenied) lines.append(trKey("noteUsbPermission"));
    else if (!m_report.usb.aoaReady) lines.append(trKey("noteUsb"));
    return lines.join(QStringLiteral("\n\n"));
}

void DoctorPage::applyReport()
{
    m_empty->setText(trKey("doctorNoReport"));
    m_notesText->setText(notesText());
    m_emptyPanel->setVisible(!m_hasReport);
    m_rowsHost->setVisible(m_hasReport);
    m_resultsCard->setMinimumHeight(!m_hasReport ? 216 : 362);
    if (!m_hasReport) {
        return;
    }

    const QString compositor = m_report.currentDesktop.isEmpty()
        ? QStringLiteral("%1 / %2").arg(m_report.session, m_report.compositor)
        : QStringLiteral("%1 / %2 (%3)")
              .arg(m_report.session, m_report.compositor, m_report.currentDesktop);
    const bool compositorOkay = !m_report.session.isEmpty() && !m_report.compositor.isEmpty();
    setRow(0, compositorOkay ? QStringLiteral("ok") : QStringLiteral("warn"), compositor);

    QString backend = m_report.displayBackend;
    if (!m_report.capturePlan.isEmpty()) {
        backend += QStringLiteral(" (%1)").arg(m_report.capturePlan.join(QStringLiteral(", ")));
    }
    if (!m_report.wlrootsVirtualOutputIpc.isEmpty()) {
        backend += QStringLiteral(" (IPC: %1)").arg(m_report.wlrootsVirtualOutputIpc);
    }
    setRow(1, m_report.backendHealthy() ? QStringLiteral("ok") : QStringLiteral("bad"), backend);

    const QString permission = m_report.uinputWritable ? trKey("permVerified") : trKey("permDenied");
    const QString input = m_report.inputBackend.isEmpty()
        ? permission
        : QStringLiteral("%1 (%2)").arg(permission, m_report.inputBackend);
    setRow(2, m_report.uinputWritable ? QStringLiteral("ok") : QStringLiteral("bad"), input);

    const QString encoder = m_status.report.encoder;
    const bool encoderIsOkay = encoderOkay(encoder);
    setRow(3, encoderIsOkay ? QStringLiteral("ok") : QStringLiteral("warn"),
           encoderIsOkay ? QStringLiteral("%1 (%2)").arg(trKey("available"), encoder)
                         : trKey("notDetected"));

    const bool portsOkay = m_status.report.signalingPort > 0 && m_status.udpPort > 0;
    setRow(4, portsOkay ? QStringLiteral("ok") : QStringLiteral("bad"),
           trKey("docPortsValue")
               .arg(m_status.report.signalingPort)
               .arg(m_status.udpPort));

    const QString joined = m_report.usb.devices.join(QStringLiteral(", "));
    QString usbText;
    QString usbKind = QStringLiteral("warn");
    if (m_report.usb.permissionDenied) {
        usbText = trKey("usbPermissionDenied");
        usbKind = QStringLiteral("bad");
    } else if (m_report.usb.aoaReady) {
        usbText = joined.isEmpty() ? trKey("usbReady")
                                   : QStringLiteral("%1 (%2)").arg(joined, trKey("usbReady"));
        usbKind = QStringLiteral("ok");
    } else if (!joined.isEmpty()) {
        usbText = QStringLiteral("%1 (%2)").arg(joined, trKey("connected"));
        usbKind = QStringLiteral("warn");
    } else {
        usbText = trKey("usbNoDevices");
        usbKind = QStringLiteral("warn");
    }
    setRow(5, usbKind, usbText);
    refreshHeader();
}

void DoctorPage::refreshHeader()
{
    if (!m_header) return;
    const bool busy = m_scanning || m_fixing;
    if (busy) {
        m_header->setTitle(m_scanning ? trKey("doctorScanningHeadline") : trKey("doctorFixingHeadline"));
        m_header->setSubtitle(m_scanning ? trKey("doctorScanningSubtitle") : trKey("doctorFixingSubtitle"));
        m_header->setMetric(m_passedMetric, QStringLiteral("-"), Theme::Tone::Muted);
        m_header->setMetric(m_warningsMetric, QStringLiteral("-"), Theme::Tone::Muted);
        return;
    }
    if (!m_hasReport) {
        m_header->setTitle(trKey("doctorTitle"));
        m_header->setSubtitle(trKey("doctorEmptySubtitle"));
        m_header->setMetric(m_passedMetric, QStringLiteral("-"), Theme::Tone::Muted);
        m_header->setMetric(m_warningsMetric, QStringLiteral("-"), Theme::Tone::Muted);
        return;
    }
    int passed = 0;
    int warnings = 0;
    QString firstIssue;
    for (int i = 0; i < 6; ++i) {
        if (m_rowKinds[i] == QStringLiteral("ok")) {
            passed++;
        } else {
            warnings++;
            if (firstIssue.isEmpty() && m_rowTitles[i]) firstIssue = m_rowTitles[i]->text();
        }
    }
    if (warnings == 0) {
        m_header->setTitle(trKey("doctorAllPassed"));
        m_header->setSubtitle(trKey("doctorAllPassedSubtitle"));
    } else if (warnings == 1) {
        m_header->setTitle(trKey("doctorChecksPassed").arg(passed));
        m_header->setSubtitle(trKey("doctorOneWarning").arg(firstIssue));
    } else {
        m_header->setTitle(trKey("doctorChecksPassed").arg(passed));
        m_header->setSubtitle(trKey("doctorWarningsCount").arg(warnings));
    }
    m_header->setMetric(m_passedMetric, QString::number(passed),
                        passed > 0 ? Theme::Tone::Success : Theme::Tone::Muted);
    m_header->setMetric(m_warningsMetric, QString::number(warnings),
                        warnings > 0 ? Theme::Tone::Warning : Theme::Tone::Muted);
}

void DoctorPage::update(const DaemonStatus &status, const DoctorReport &report,
                        bool hasReport)
{
    m_status = status;
    m_report = report;
    m_hasReport = hasReport;
    applyReport();
    refreshHeader();
}

void DoctorPage::setBusy(bool scanning, bool fixing)
{
    m_scanning = scanning;
    m_fixing = fixing;
    const bool busy = scanning || fixing;
    m_scan->setEnabled(!busy);
    m_fix->setEnabled(!busy);
    m_scan->setBusy(scanning);
    m_scan->setText(scanning ? trKey("checking") : trKey("scan"));
    m_fix->setText(fixing ? trKey("fixing") : trKey("autoFix"));
    m_progress->setVisible(busy);
    m_progress->setRunning(busy);
    if (m_resultsCard) {
        m_resultsCard->setMinimumHeight(!m_hasReport ? 216 : (busy ? 380 : 362));
    }
    if (m_rowsHost && m_rowsHost->isVisible()) {
        UiKit::setWidgetOpacity(m_rowsHost, busy ? 0.45 : 1.0, 160);
    }
    if (m_emptyPanel && m_emptyPanel->isVisible()) {
        UiKit::setWidgetOpacity(m_emptyPanel, busy ? 0.45 : 1.0, 160);
    }
    refreshHeader();
}

void DoctorPage::retranslate()
{
    m_resultsCard->setTitle(trKey("doctorResults"));
    m_notesCard->setTitle(trKey("docTipTitle"));
    m_passedMetric.caption->setText(trKey("passed"));
    m_warningsMetric.caption->setText(trKey("warnings"));
    const char *rowKeys[6] = {"docCompositor", "docBackend", "docUinput",
                              "docEncoder", "portsTitle", "docUsb"};
    for (int index = 0; index < 6; ++index) {
        m_rowTitles[index]->setText(trKey(rowKeys[index]));
    }
    m_empty->setText(trKey("doctorNoReport"));
    m_scan->setText(m_scanning ? trKey("checking") : trKey("scan"));
    m_fix->setText(m_fixing ? trKey("fixing") : trKey("autoFix"));
    if (m_hasReport) {
        applyReport();
    } else {
        m_notesText->setText(notesText());
        m_empty->setText(trKey("doctorNoReport"));
    }
    refreshHeader();
}
