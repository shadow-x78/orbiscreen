#include "pages/displaypage.h"

#include "i18n.h"
#include "motion.h"
#include "theme.h"
#include "uikit.h"

#include <QAbstractButton>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

namespace {

QString t(const char *key)
{
    return I18n::instance().t(QString::fromLatin1(key));
}

struct Resolution {
    int width;
    int height;
    const char *label;
};

const Resolution kResolutions[] = {
    {1920, 1080, "1080p"}, {2560, 1536, "2.5K"}, {1920, 1152, "1152p"},
    {2560, 1600, "1600p"}, {2880, 1800, "1800p"}, {1280, 768, "768p"},
    {1280, 800, "800p"},
};

const int kFramerates[] = {30, 60, 90, 120};

QFrame *insetPanel(QWidget *parent)
{
    auto *panel = new QFrame(parent);
    panel->setObjectName(QStringLiteral("InsetPanel"));
    panel->setFrameShape(QFrame::NoFrame);
    panel->setAttribute(Qt::WA_StyledBackground, true);
    panel->setStyleSheet(QStringLiteral(
        "QFrame#InsetPanel { background: %1; border: 1px solid %2; border-radius: 12px; }")
        .arg(Theme::colors().surfaceAlt.name(), Theme::colors().border.name()));
    return panel;
}

QVBoxLayout *field(const QString &captionText, UiKit::Select *control, QLabel **captionLabel)
{
    auto *box = new QVBoxLayout;
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(6);
    auto *label = UiKit::caption(captionText);
    box->addWidget(label);
    box->addWidget(control);
    if (captionLabel) *captionLabel = label;
    return box;
}

}

DisplayPage::DisplayPage(QWidget *parent)
    : QWidget(parent)
    , m_appliedResolution(1920, 1080)
    , m_appliedFps(60)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto *scroll = new UiKit::PageScroll(this);
    QVBoxLayout *layout = scroll->contentLayout();
    layout->setSpacing(Theme::Metrics::cardGap);

    m_header = new UiKit::PageHeader(scroll);
    m_fpsMetric = m_header->addMetric(t("framerate"));
    m_encoderMetric = m_header->addMetric(t("encoder"));
    layout->addWidget(m_header);

    auto *grid = new UiKit::ResponsiveColumns(2, scroll);
    grid->setGap(Theme::Metrics::gridGap);

    auto *leftColumn = new QWidget(grid);
    auto *leftLayout = new QVBoxLayout(leftColumn);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(Theme::Metrics::gridGap);

    auto *rightColumn = new QWidget(grid);
    auto *rightLayout = new QVBoxLayout(rightColumn);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(Theme::Metrics::gridGap);

    m_geometryCard = UiKit::card(Theme::Glyph::Monitor, t("resGroup"), leftColumn);
    auto *geometryRow = new QHBoxLayout;
    geometryRow->setContentsMargins(0, 0, 0, 0);
    geometryRow->setSpacing(12);
    m_fields = new QWidget(m_geometryCard);
    auto *fieldsRow = new QHBoxLayout(m_fields);
    fieldsRow->setContentsMargins(0, 0, 0, 0);
    fieldsRow->setSpacing(12);
    m_resolution = UiKit::comboBox();
    for (const Resolution &resolution : kResolutions) {
        m_resolution->addItem(QString::fromLatin1(resolution.label),
                              QVariant::fromValue(QSize(resolution.width, resolution.height)));
    }
    m_fps = UiKit::comboBox();
    for (int fps : kFramerates) {
        m_fps->addItem(QStringLiteral("%1 Hz").arg(fps), fps);
    }
    fieldsRow->addLayout(field(t("resolution"), m_resolution, &m_resolutionCaption), 3);
    fieldsRow->addLayout(field(t("framerate"), m_fps, &m_fpsCaption), 2);
    geometryRow->addWidget(m_fields, 1);
    m_apply = UiKit::button(t("resolutionApply"), Theme::Glyph::CheckMark,
                            QStringLiteral("primary"));
    auto *applyCell = new QVBoxLayout;
    applyCell->setContentsMargins(0, 0, 0, 0);
    applyCell->addStretch(1);
    applyCell->addWidget(m_apply);
    geometryRow->addLayout(applyCell, 0);
    m_geometryCard->body()->addLayout(geometryRow);
    m_progress = new UiKit::IndeterminateProgress(m_geometryCard);
    m_progress->hide();
    m_geometryCard->body()->addWidget(m_progress);
    leftLayout->addWidget(m_geometryCard);

    m_inputCard = UiKit::card(Theme::Glyph::Touch, t("inputGroup"), leftColumn);
    auto *inputRow = new QHBoxLayout;
    inputRow->setContentsMargins(0, 0, 0, 0);
    inputRow->setSpacing(12);
    const Theme::Glyph inputGlyphs[2] = {Theme::Glyph::Touch, Theme::Glyph::Pen};
    for (int index = 0; index < 2; ++index) {
        auto *panel = insetPanel(m_inputCard);
        auto *panelLayout = new QHBoxLayout(panel);
        panelLayout->setContentsMargins(12, 12, 12, 12);
        panelLayout->setSpacing(10);
        auto *tile = new UiKit::IconTile(inputGlyphs[index], Theme::Tone::Accent,
                                         Theme::Metrics::iconTileSize, panel);
        panelLayout->addWidget(tile, 0, Qt::AlignVCenter);
        auto *text = new QVBoxLayout;
        text->setContentsMargins(0, 0, 0, 0);
        text->setSpacing(2);
        auto *title = UiKit::label(QString(), QStringLiteral("BodyStrong"), true);
        title->setFont(Theme::font(Theme::FontRole::Label));
        auto *desc = UiKit::label(QString(), QStringLiteral("Small"), true);
        text->addWidget(title);
        text->addWidget(desc);
        panelLayout->addLayout(text, 1);
        if (index == 0) {
            m_touchTitle = title;
            m_touchDesc = desc;
        } else {
            m_stylusTitle = title;
            m_stylusDesc = desc;
        }
        inputRow->addWidget(panel, 1);
    }
    m_inputCard->body()->addLayout(inputRow);
    leftLayout->addWidget(m_inputCard);
    leftLayout->addStretch(1);

    m_encoderCard = UiKit::card(Theme::Glyph::Chip, t("encoder"), rightColumn);
    auto *encoderPanel = insetPanel(m_encoderCard);
    auto *encoderLayout = new QHBoxLayout(encoderPanel);
    encoderLayout->setContentsMargins(12, 10, 12, 10);
    encoderLayout->setSpacing(0);
    m_encoder = UiKit::label(QStringLiteral("-"), QString(), false);
    m_encoder->setFont(Theme::mono(13, true));
    m_encoder->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_encoder->setLayoutDirection(Qt::LeftToRight);
    m_encoder->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    encoderLayout->addWidget(m_encoder, 1);
    m_encoderCard->body()->addWidget(encoderPanel);
    rightLayout->addWidget(m_encoderCard);

    m_systemCard = UiKit::card(Theme::Glyph::Login, t("systemGroup"), rightColumn);
    auto *systemRow = new QHBoxLayout;
    systemRow->setContentsMargins(0, 0, 0, 0);
    systemRow->setSpacing(12);
    auto *systemText = new QVBoxLayout;
    systemText->setContentsMargins(0, 0, 0, 0);
    systemText->setSpacing(2);
    m_autostartTitle = UiKit::label(t("autostart"), QStringLiteral("BodyStrong"), true);
    m_autostartTitle->setFont(Theme::font(Theme::FontRole::Label));
    m_autostartDesc = UiKit::label(t("autostartDesc"), QStringLiteral("Small"), true);
    systemText->addWidget(m_autostartTitle);
    systemText->addWidget(m_autostartDesc);
    systemRow->addLayout(systemText, 1);
    m_autostart = UiKit::toggle(false);
    systemRow->addWidget(m_autostart, 0, Qt::AlignVCenter);
    m_systemCard->body()->addLayout(systemRow);
    rightLayout->addWidget(m_systemCard);
    rightLayout->addStretch(1);

    grid->addWidget(leftColumn, 584);
    grid->addWidget(rightColumn, 392);
    layout->addWidget(grid);
    layout->addStretch(1);
    outer->addWidget(scroll);

    connect(m_apply, &QAbstractButton::clicked, this, &DisplayPage::applySelection);
    connect(m_resolution, &QComboBox::currentIndexChanged, this,
            &DisplayPage::updateApplyState);
    connect(m_fps, &QComboBox::currentIndexChanged, this, &DisplayPage::updateApplyState);
    connect(m_autostart, &QAbstractButton::toggled, this, [this](bool enabled) {
        if (!m_updating) {
            m_pendingAutostart = true;
            emit autostartChanged(enabled);
        }
    });

    retranslate();
    refreshHeader();
    updateApplyState();
}

void DisplayPage::setDesktopName(const QString &desktop)
{
    if (m_desktopName == desktop) return;
    m_desktopName = desktop;
    refreshHeader();
}

void DisplayPage::refreshHeader()
{
    if (!m_header) return;
    if (m_applying) {
        m_header->setTitle(t("displayApplyingTitle"));
    } else {
        m_header->setTitle(QStringLiteral("%1 × %2")
                               .arg(m_appliedResolution.width())
                               .arg(m_appliedResolution.height()));
    }
    m_header->setSubtitle(m_desktopName.isEmpty()
                              ? t("displaySubtitle")
                              : t("displaySubtitleWithDesktop").arg(m_desktopName));
    m_header->setMetric(m_fpsMetric, QStringLiteral("%1 Hz").arg(m_appliedFps),
                        Theme::Tone::Accent);
    const QString encoder = m_encoderText.isEmpty() ? QStringLiteral("-") : m_encoderText;
    const bool okay = encoder != QStringLiteral("-");
    m_header->setMetric(m_encoderMetric, encoder,
                        okay ? Theme::Tone::Success : Theme::Tone::Muted);
}

void DisplayPage::update(const DaemonStatus &status, bool autostart)
{
    const StatusReport &report = status.report;
    m_appliedResolution = QSize(report.displayWidth, report.displayHeight);
    m_appliedFps = report.displayFps;
    m_encoderText = report.encoder.isEmpty() ? QStringLiteral("-") : report.encoder;
    if (m_encoderText.compare(QStringLiteral("unknown"), Qt::CaseInsensitive) == 0
        || m_encoderText.compare(QStringLiteral("none"), Qt::CaseInsensitive) == 0) {
        m_encoderText = QStringLiteral("-");
    }
    m_encoder->setText(m_encoderText);

    if (!m_applying) {
        m_updating = true;
        const int resolutionIndex =
            m_resolution->findData(QVariant::fromValue(m_appliedResolution));
        if (resolutionIndex >= 0) m_resolution->setCurrentIndex(resolutionIndex);
        const int fpsIndex = m_fps->findData(report.displayFps);
        if (fpsIndex >= 0) m_fps->setCurrentIndex(fpsIndex);
        m_updating = false;
    }
    setAutostart(autostart);
    refreshHeader();
    updateApplyState();
}

void DisplayPage::setAutostart(bool enabled)
{
    if (!m_autostart) return;
    if (m_autostart->isChecked() == enabled) {
        m_pendingAutostart = false;
        return;
    }
    m_updating = true;
    m_autostart->setChecked(enabled);
    m_updating = false;
    m_pendingAutostart = false;
}

void DisplayPage::updateApplyState()
{
    if (!m_apply) return;
    if (m_applying || m_pendingResolution) {
        m_apply->setEnabled(false);
        return;
    }
    m_apply->setEnabled(true);
    m_apply->setText(t("resolutionApply"));
}

void DisplayPage::setApplying(bool applying)
{
    m_applying = applying;
    m_pendingResolution = applying;
    m_resolution->setEnabled(!applying);
    m_fps->setEnabled(!applying);
    UiKit::setWidgetOpacity(m_fields, applying ? 0.45 : 1.0, Motion::normal());
    if (applying) {
        m_apply->setText(t("resolutionApplying"));
        m_apply->setEnabled(false);
        m_progress->show();
        m_progress->setRunning(true);
    } else {
        m_apply->setText(t("resolutionApply"));
        m_progress->setRunning(false);
        m_progress->hide();
        m_apply->setEnabled(true);
    }
    refreshHeader();
}

void DisplayPage::applySelection()
{
    if (m_applying || !m_resolution || !m_fps) return;
    const QSize resolution = m_resolution->currentData().toSize();
    const int fps = m_fps->currentData().toInt();
    if (!resolution.isValid() || fps <= 0) return;
    setApplying(true);
    emit resolutionApplyRequested(resolution.width(), resolution.height(), fps);
}

void DisplayPage::resolutionApplied()
{
    if (!m_applying) return;
    setApplying(false);
    updateApplyState();
}

void DisplayPage::retranslate()
{
    m_geometryCard->setTitle(t("resGroup"));
    m_encoderCard->setTitle(t("encoder"));
    m_inputCard->setTitle(t("inputGroup"));
    m_systemCard->setTitle(t("systemGroup"));
    m_resolutionCaption->setText(t("resolution"));
    m_fpsCaption->setText(t("framerate"));
    m_fpsMetric.caption->setText(t("framerate"));
    m_encoderMetric.caption->setText(t("encoder"));
    m_apply->setText(m_applying ? t("resolutionApplying") : t("resolutionApply"));
    m_touchTitle->setText(t("touchScreen"));
    m_touchDesc->setText(t("touchDesc"));
    m_stylusTitle->setText(t("stylus"));
    m_stylusDesc->setText(t("stylusDesc"));
    m_autostartTitle->setText(t("autostart"));
    m_autostartDesc->setText(t("autostartDesc"));
    m_encoder->setText(m_encoderText.isEmpty() ? QStringLiteral("-") : m_encoderText);
    refreshHeader();
}
