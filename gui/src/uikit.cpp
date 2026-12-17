// Orbiscreen - Qt GUI reusable widgets (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "uikit.h"

#include "i18n.h"
#include "motion.h"

#include <QApplication>
#include <QDesktopServices>
#include <QEnterEvent>
#include <QFocusEvent>
#include <QEasingCurve>
#include <QFontMetricsF>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>
#include <QHideEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QResizeEvent>
#include <QShowEvent>
#include <QStyle>
#include <QTextOption>
#include <QTimer>
#include <QUrl>
#include <QVariantAnimation>
#include <QVBoxLayout>
#include <QtMath>

namespace {

QColor mixColor(const QColor &a, const QColor &b, qreal t)
{
    const qreal ratio = qBound<qreal>(0.0, t, 1.0);
    return QColor::fromRgbF(
        a.redF() + (b.redF() - a.redF()) * ratio,
        a.greenF() + (b.greenF() - a.greenF()) * ratio,
        a.blueF() + (b.blueF() - a.blueF()) * ratio,
        a.alphaF() + (b.alphaF() - a.alphaF()) * ratio);
}

struct ButtonPalette {
    QColor background;
    QColor border;
    QColor foreground;
    QColor hoverBackground;
    QColor hoverBorder;
    QColor hoverForeground;
    QColor pressBackground;
    QColor pressBorder;
    QColor pressForeground;
};

ButtonPalette buttonPalette(const QString &variant, bool enabled)
{
    const Theme::Colors &c = Theme::colors();
    ButtonPalette p;
    if (!enabled) {
        p.background = variant == QStringLiteral("ghost") ? QColor(0, 0, 0, 0) : c.surfaceAlt;
        p.border = variant == QStringLiteral("ghost") ? QColor(0, 0, 0, 0) : c.border;
        p.foreground = c.muted;
        p.hoverBackground = p.background;
        p.hoverBorder = p.border;
        p.hoverForeground = p.foreground;
        p.pressBackground = p.background;
        p.pressBorder = p.border;
        p.pressForeground = p.foreground;
        return p;
    }
    if (variant == QStringLiteral("primary")) {
        p.background = c.accent;
        p.border = c.accent;
        p.foreground = c.accentText;
        p.hoverBackground = c.accentHover;
        p.hoverBorder = c.accentHover;
        p.hoverForeground = c.accentText;
        p.pressBackground = c.accentPress;
        p.pressBorder = c.accentPress;
        p.pressForeground = c.accentText;
    } else if (variant == QStringLiteral("danger")) {
        p.background = c.dangerSoft;
        p.border = c.dangerBorder;
        p.foreground = c.danger;
        p.hoverBackground = mixColor(c.dangerSoft, c.danger, 0.08);
        p.hoverBorder = c.danger;
        p.hoverForeground = c.danger;
        p.pressBackground = mixColor(c.dangerSoft, c.danger, 0.16);
        p.pressBorder = c.danger;
        p.pressForeground = c.danger;
    } else if (variant == QStringLiteral("ghost")) {
        p.background = QColor(0, 0, 0, 0);
        p.border = QColor(0, 0, 0, 0);
        p.foreground = c.muted;
        p.hoverBackground = c.surfaceHover;
        p.hoverBorder = QColor(0, 0, 0, 0);
        p.hoverForeground = c.text;
        p.pressBackground = c.surfaceAlt;
        p.pressBorder = QColor(0, 0, 0, 0);
        p.pressForeground = c.text;
    } else {
        p.background = c.surfaceAlt;
        p.border = c.border;
        p.foreground = c.text;
        p.hoverBackground = c.surfaceHover;
        p.hoverBorder = c.borderStrong;
        p.hoverForeground = c.text;
        p.pressBackground = mixColor(c.surfaceHover, c.border, 0.28);
        p.pressBorder = c.borderStrong;
        p.pressForeground = c.text;
    }
    return p;
}

void setLabelColor(QLabel *label, const QColor &color)
{
    label->setStyleSheet(QStringLiteral("color: %1;").arg(color.name()));
}

}

namespace UiKit {

GlyphWidget::GlyphWidget(Theme::Glyph glyph, int size, const QColor &color, QWidget *parent)
    : QWidget(parent)
    , m_glyph(glyph)
    , m_color(color)
    , m_size(size)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

void GlyphWidget::setGlyph(Theme::Glyph glyph)
{
    if (m_glyph == glyph) return;
    m_glyph = glyph;
    update();
}

void GlyphWidget::setColor(const QColor &color)
{
    if (m_color == color) return;
    m_color = color;
    update();
}

void GlyphWidget::setGlyphSize(int size)
{
    if (m_size == size) return;
    m_size = size;
    updateGeometry();
    update();
}

QSize GlyphWidget::sizeHint() const
{
    return QSize(m_size, m_size);
}

QSize GlyphWidget::minimumSizeHint() const
{
    return sizeHint();
}

QColor GlyphWidget::resolvedColor() const
{
    return m_color.isValid() ? m_color : Theme::colors().text;
}

void GlyphWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    const qreal side = qMin(width(), height());
    const QRectF rect((width() - side) / 2.0, (height() - side) / 2.0, side, side);
    Theme::paintGlyph(&painter, m_glyph, rect, resolvedColor());
}

LogoWidget::LogoWidget(int size, QWidget *parent)
    : QWidget(parent)
    , m_size(size)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedSize(size, size);
}

void LogoWidget::setLogoSize(int size)
{
    m_size = size;
    setFixedSize(size, size);
    update();
}

QSize LogoWidget::sizeHint() const
{
    return QSize(m_size, m_size);
}

QSize LogoWidget::minimumSizeHint() const
{
    return sizeHint();
}

void LogoWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    const QPixmap pixmap = Theme::mark(m_size, devicePixelRatioF());
    painter.drawPixmap(QPointF((width() - m_size) / 2.0, (height() - m_size) / 2.0), pixmap);
}

IconTile::IconTile(Theme::Glyph glyph, Theme::Tone tone, int size, QWidget *parent)
    : QWidget(parent)
    , m_glyph(glyph)
    , m_tone(tone)
    , m_size(size)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedSize(size, size);
}

void IconTile::setGlyph(Theme::Glyph glyph)
{
    if (m_glyph == glyph) return;
    m_glyph = glyph;
    update();
}

void IconTile::setTone(Theme::Tone tone)
{
    if (m_tone == tone) return;
    m_tone = tone;
    update();
}

void IconTile::setTileSize(int size)
{
    m_size = size;
    setFixedSize(size, size);
    update();
}

QSize IconTile::sizeHint() const
{
    return QSize(m_size, m_size);
}

QSize IconTile::minimumSizeHint() const
{
    return sizeHint();
}

void IconTile::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::ToneColors colors = Theme::tone(m_tone);
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, Theme::Radius::iconTile, Theme::Radius::iconTile);
    painter.fillPath(path, colors.soft);
    painter.setPen(QPen(colors.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    const qreal glyphSide = qRound(m_size * 0.60);
    const QRectF glyphRect((width() - glyphSide) / 2.0, (height() - glyphSide) / 2.0,
                           glyphSide, glyphSide);
    Theme::paintGlyph(&painter, m_glyph, glyphRect, colors.base);
}

Card::Card(Theme::Glyph glyph, const QString &title, QWidget *parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("Card"));
    setFrameShape(QFrame::NoFrame);
    setAttribute(Qt::WA_StyledBackground, false);
    setAutoFillBackground(false);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(24.0);
    shadow->setOffset(0.0, 8.0);
    shadow->setColor(Theme::colors().shadow);
    setGraphicsEffect(shadow);

    auto *outer = new QVBoxLayout(this);
    const int padding = Theme::Metrics::cardPadding + 1;
    outer->setContentsMargins(padding, padding, padding, padding);
    outer->setSpacing(Theme::Metrics::cardGap);

    m_headerLayout = new QHBoxLayout;
    m_headerLayout->setContentsMargins(0, 0, 0, 0);
    m_headerLayout->setSpacing(10);
    m_icon = new IconTile(glyph, Theme::Tone::Accent, Theme::Metrics::iconTileSize, this);
    m_title = new QLabel(title, this);
    m_title->setProperty("themeFont", int(Theme::FontRole::SectionTitle));
    m_title->setFont(Theme::font(Theme::FontRole::SectionTitle));
    m_title->setObjectName(QStringLiteral("CardTitle"));
    m_title->setTextFormat(Qt::PlainText);
    m_headerLayout->addWidget(m_icon, 0, Qt::AlignVCenter);
    m_headerLayout->addWidget(m_title, 0, Qt::AlignVCenter);
    m_headerLayout->addStretch(1);
    outer->addLayout(m_headerLayout);

    m_body = new QVBoxLayout;
    m_body->setContentsMargins(0, 0, 0, 0);
    m_body->setSpacing(Theme::Metrics::cardGap);
    outer->addLayout(m_body);
}

void Card::setTitle(const QString &title)
{
    m_title->setText(title);
}

void Card::setIconGlyph(Theme::Glyph glyph)
{
    m_icon->setGlyph(glyph);
}

void Card::setIconTone(Theme::Tone tone)
{
    m_icon->setTone(tone);
}

void Card::setBodySpacing(int spacing)
{
    m_body->setSpacing(spacing);
}

void Card::setSpacing(int spacing)
{
    if (auto *box = qobject_cast<QVBoxLayout *>(layout())) box->setSpacing(spacing);
}

void Card::setPadding(int padding)
{
    const int inset = padding + 1;
    if (auto *box = qobject_cast<QVBoxLayout *>(layout())) {
        box->setContentsMargins(inset, inset, inset, inset);
    }
}

void Card::setHeaderStretch(bool enabled)
{
    if (m_headerLayout && m_headerLayout->count() > 2) {
        m_headerLayout->setStretch(2, enabled ? 1 : 0);
    }
}

void Card::addHeaderWidget(QWidget *widget, int stretch)
{
    m_headerLayout->addWidget(widget, stretch, Qt::AlignVCenter);
}

QSize Card::sizeHint() const
{
    return QFrame::sizeHint();
}

void Card::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, Theme::Radius::card, Theme::Radius::card);
    painter.fillPath(path, c.surface);
    painter.setPen(QPen(c.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
}

OrbiButton::OrbiButton(const QString &text, Theme::Glyph glyph, const QString &variant,
                       bool small, QWidget *parent)
    : QAbstractButton(parent)
    , m_text(text)
    , m_glyph(glyph)
    , m_variant(variant.isEmpty() ? QStringLiteral("secondary") : variant)
    , m_small(small)
{
    QAbstractButton::setText(text);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedHeight(Theme::Metrics::controlHeight);
    m_hoverAnim = new QPropertyAnimation(this, "hoverProgress", this);
    m_hoverAnim->setEasingCurve(Motion::outCubic());
    m_rotateAnim = new QPropertyAnimation(this, "rotation", this);
    m_rotateAnim->setStartValue(0.0);
    m_rotateAnim->setEndValue(360.0);
    m_rotateAnim->setDuration(900);
    m_rotateAnim->setLoopCount(-1);
    m_rotateAnim->setEasingCurve(QEasingCurve::Linear);
    setFixedSize(sizeHint());
}

void OrbiButton::setText(const QString &text)
{
    m_text = text;
    QAbstractButton::setText(text);
    setFixedSize(sizeHint());
    updateGeometry();
    update();
}

void OrbiButton::setVariant(const QString &variant)
{
    const QString value = variant.isEmpty() ? QStringLiteral("secondary") : variant;
    if (m_variant == value) return;
    m_variant = value;
    setFixedSize(sizeHint());
    update();
}

void OrbiButton::setGlyph(Theme::Glyph glyph)
{
    if (m_glyph == glyph) return;
    m_glyph = glyph;
    setFixedSize(sizeHint());
    update();
}

void OrbiButton::setSmall(bool small)
{
    if (m_small == small) return;
    m_small = small;
    setFixedHeight(Theme::Metrics::controlHeight);
    setFixedSize(sizeHint());
    updateGeometry();
    update();
}

void OrbiButton::setBusy(bool busy)
{
    if (m_busy == busy) return;
    m_busy = busy;
    if (busy && Motion::enabled()) {
        m_rotateAnim->start();
    } else {
        m_rotateAnim->stop();
        setRotation(0.0);
    }
    update();
}

void OrbiButton::setHoverProgress(qreal progress)
{
    m_hoverProgress = progress;
    update();
}

void OrbiButton::setRotation(qreal rotation)
{
    m_rotation = rotation;
    update();
}

QSize OrbiButton::sizeHint() const
{
    QFont f = Theme::font(Theme::FontRole::Button);
    const QFontMetricsF fm(f);
    const int height = Theme::Metrics::controlHeight;
    const int padding = m_variant == QStringLiteral("ghost") ? 12 : 16;
    const int iconSize = m_glyph == Theme::Glyph::Copy ? 20 : Theme::Metrics::buttonIconSize;
    const bool hasText = !m_text.isEmpty();
    const bool hasGlyph = m_glyph != Theme::Glyph::Count;
    if (!hasText && hasGlyph) {
        return QSize(height, height);
    }
    qreal content = hasText ? fm.horizontalAdvance(m_text) : 0.0;
    if (hasGlyph) {
        content += iconSize;
        if (hasText) content += 8.0;
    }
    return QSize(qMax(height, qCeil(content) + padding * 2), height);
}

QSize OrbiButton::minimumSizeHint() const
{
    return sizeHint();
}

void OrbiButton::animateHover(bool hovered)
{
    const qreal target = hovered ? 1.0 : 0.0;
    m_hoverAnim->stop();
    if (!Motion::enabled()) {
        setHoverProgress(target);
        return;
    }
    m_hoverAnim->setDuration(Motion::fast());
    m_hoverAnim->setStartValue(m_hoverProgress);
    m_hoverAnim->setEndValue(target);
    m_hoverAnim->start();
}

void OrbiButton::enterEvent(QEnterEvent *event)
{
    QAbstractButton::enterEvent(event);
    animateHover(true);
}

void OrbiButton::leaveEvent(QEvent *event)
{
    QAbstractButton::leaveEvent(event);
    animateHover(false);
}

void OrbiButton::focusInEvent(QFocusEvent *event)
{
    QAbstractButton::focusInEvent(event);
    update();
}

void OrbiButton::focusOutEvent(QFocusEvent *event)
{
    QAbstractButton::focusOutEvent(event);
    update();
}

void OrbiButton::pushButtonPress()
{
    update();
}

void OrbiButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const bool enabled = isEnabled();
    const ButtonPalette p = buttonPalette(m_variant, enabled);
    QColor background = p.background;
    QColor border = p.border;
    QColor foreground = p.foreground;
    if (m_hoverProgress > 0.0) {
        background = mixColor(background, p.hoverBackground, m_hoverProgress);
        border = mixColor(border, p.hoverBorder, m_hoverProgress);
        foreground = mixColor(foreground, p.hoverForeground, m_hoverProgress);
    }
    if (isDown() && enabled) {
        background = p.pressBackground;
        border = p.pressBorder;
        foreground = p.pressForeground;
    }
    const qreal radius = Theme::Radius::control;
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, radius, radius);
    if (background.alpha() > 0) {
        painter.fillPath(path, background);
    }
    if (border.alpha() > 0) {
        painter.setPen(QPen(border, 1.0));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(path);
    }
    if (hasFocus() && enabled) {
        painter.setPen(QPen(c.focusRing, 1.5));
        painter.setBrush(Qt::NoBrush);
        QPainterPath focusPath;
        focusPath.addRoundedRect(QRectF(this->rect()).adjusted(1.5, 1.5, -1.5, -1.5),
                                 radius - 1.0, radius - 1.0);
        painter.drawPath(focusPath);
    }

    QFont f = Theme::font(Theme::FontRole::Button);
    painter.setFont(f);
    const QFontMetricsF fm(f);
    const int iconSize = m_glyph == Theme::Glyph::Copy ? 20 : Theme::Metrics::buttonIconSize;
    const bool hasText = !m_text.isEmpty();
    const bool hasGlyph = m_glyph != Theme::Glyph::Count;
    const qreal gap = (hasText && hasGlyph) ? 8.0 : 0.0;
    const qreal textWidth = hasText ? fm.horizontalAdvance(m_text) : 0.0;
    const qreal contentWidth = (hasGlyph ? iconSize : 0.0) + gap + textWidth;
    qreal x = (width() - contentWidth) / 2.0;
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    const auto drawGlyph = [&](qreal glyphX) {
        const QRectF glyphRect(glyphX, (height() - iconSize) / 2.0, iconSize, iconSize);
        if (m_busy && m_rotation != 0.0) {
            painter.save();
            painter.translate(glyphRect.center());
            painter.rotate(m_rotation);
            Theme::paintGlyph(&painter, m_glyph,
                              QRectF(-iconSize / 2.0, -iconSize / 2.0, iconSize, iconSize),
                              foreground);
            painter.restore();
        } else {
            Theme::paintGlyph(&painter, m_glyph, glyphRect, foreground);
        }
    };
    if (rtl && hasText && hasGlyph) {
        painter.setPen(foreground);
        painter.drawText(QRectF(x, 0, textWidth + 2.0, height()),
                         Qt::AlignLeft | Qt::AlignVCenter, m_text);
        x += textWidth + gap;
        drawGlyph(x);
    } else {
        if (hasGlyph) {
            drawGlyph(x);
            x += iconSize + gap;
        }
        if (hasText) {
            painter.setPen(foreground);
            painter.drawText(QRectF(x, 0, textWidth + 2.0, height()),
                             Qt::AlignLeft | Qt::AlignVCenter, m_text);
        }
    }
}

Switch::Switch(bool checked, QWidget *parent)
    : QAbstractButton(parent)
{
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setFixedSize(44, 24);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_anim = new QPropertyAnimation(this, "progress", this);
    m_anim->setEasingCurve(Motion::outCubic());
    m_progress = checked ? 1.0 : 0.0;
    setChecked(checked);
}

void Switch::setProgress(qreal progress)
{
    m_progress = progress;
    update();
}

QSize Switch::sizeHint() const
{
    return QSize(44, 24);
}

void Switch::animateTo(bool checked)
{
    const qreal target = checked ? 1.0 : 0.0;
    if (!m_anim) {
        setProgress(target);
        return;
    }
    m_anim->stop();
    if (!Motion::enabled()) {
        setProgress(target);
        return;
    }
    m_anim->setDuration(Motion::normal());
    m_anim->setStartValue(m_progress);
    m_anim->setEndValue(target);
    m_anim->start();
}

void Switch::checkStateSet()
{
    animateTo(isChecked());
}

void Switch::nextCheckState()
{
    QAbstractButton::nextCheckState();
    animateTo(isChecked());
}

void Switch::focusInEvent(QFocusEvent *event)
{
    QAbstractButton::focusInEvent(event);
    update();
}

void Switch::focusOutEvent(QFocusEvent *event)
{
    QAbstractButton::focusOutEvent(event);
    update();
}

void Switch::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const qreal t = qBound<qreal>(0.0, m_progress, 1.0);
    const QRectF track = QRectF(0.0, (height() - 24.0) / 2.0, 44.0, 24.0);
    QColor offBackground = isEnabled() ? c.surfaceAlt : c.surface;
    QColor onBackground = isEnabled() ? c.accent : mixColor(c.surfaceAlt, c.muted, 0.35);
    QColor background = mixColor(offBackground, onBackground, t);
    QColor border = mixColor(c.borderStrong, isEnabled() ? c.accent : c.muted, t);
    QPainterPath path;
    path.addRoundedRect(track.adjusted(0.5, 0.5, -0.5, -0.5), 12.0, 12.0);
    painter.fillPath(path, background);
    painter.setPen(QPen(border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    const qreal knobX = 12.0 + 20.0 * t;
    const QPointF knobCenter(knobX, height() / 2.0);
    painter.setPen(QPen(mixColor(c.borderStrong, background, 0.4), 1.0));
    painter.setBrush(isEnabled() ? c.surface : c.surfaceAlt);
    painter.drawEllipse(knobCenter, 8.5, 8.5);
    if (hasFocus()) {
        painter.setPen(QPen(c.focusRing, 1.5));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(QRectF(this->rect()).adjusted(1.0, 1.0, -1.0, -1.0), 12.0,
                                12.0);
    }
}

Select::Select(QWidget *parent)
    : QComboBox(parent)
{
    setFixedHeight(Theme::Metrics::controlHeight);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumWidth(96);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
}

QSize Select::sizeHint() const
{
    return QSize(qMax(96, QComboBox::sizeHint().width()), Theme::Metrics::controlHeight);
}

QSize Select::minimumSizeHint() const
{
    return QSize(96, Theme::Metrics::controlHeight);
}

void Select::focusInEvent(QFocusEvent *event)
{
    QComboBox::focusInEvent(event);
    update();
}

void Select::focusOutEvent(QFocusEvent *event)
{
    QComboBox::focusOutEvent(event);
    update();
}

void Select::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const bool enabled = isEnabled();
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, Theme::Radius::control, Theme::Radius::control);
    painter.fillPath(path, c.surfaceAlt);
    QColor border = c.border;
    if (!enabled) border = c.border;
    else if (hasFocus()) border = c.accent;
    painter.setPen(QPen(border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    QFont f = Theme::font(Theme::FontRole::Body);
    f.setPixelSize(13);
    painter.setFont(f);
    painter.setPen(enabled ? c.text : c.muted);
    const QFontMetricsF fm(f);
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    const int chevronSize = 16;
    const qreal chevronX = rtl ? 10.0 : width() - 10.0 - chevronSize;
    const QRectF textRect = rtl
        ? QRectF(10.0 + chevronSize + 6.0, 0, width() - 10.0 - chevronSize - 6.0 - 12.0, height())
        : QRectF(12.0, 0, width() - 12.0 - 10.0 - chevronSize - 6.0, height());
    const QString text = fm.elidedText(currentText(), Qt::ElideRight, textRect.width());
    painter.drawText(textRect, (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter, text);
    Theme::paintGlyph(&painter, Theme::Glyph::Chevron,
                      QRectF(chevronX, (height() - chevronSize) / 2.0, chevronSize, chevronSize),
                      enabled ? c.muted : mixColor(c.muted, c.border, 0.5));
    if (hasFocus() && enabled) {
        painter.setPen(QPen(c.focusRing, 1.5));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(QRectF(this->rect()).adjusted(1.5, 1.5, -1.5, -1.5),
                                Theme::Radius::control - 1.0, Theme::Radius::control - 1.0);
    }
}

IndeterminateProgress::IndeterminateProgress(QWidget *parent)
    : QWidget(parent)
{
    setFixedHeight(4);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_anim = new QPropertyAnimation(this, "phase", this);
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);
    m_anim->setDuration(Motion::indeterminate() > 0 ? 1400 : 1);
    m_anim->setLoopCount(-1);
    m_anim->setEasingCurve(Motion::inOutSine());
}

void IndeterminateProgress::setRunning(bool running)
{
    if (m_running == running) return;
    m_running = running;
    syncAnimation();
    update();
}

void IndeterminateProgress::setPhase(qreal phase)
{
    m_phase = phase;
    update();
}

QSize IndeterminateProgress::sizeHint() const
{
    return QSize(160, 4);
}

void IndeterminateProgress::syncAnimation()
{
    if (m_running && isVisible() && Motion::enabled()) {
        if (m_anim->state() != QAbstractAnimation::Running) {
            m_anim->setDuration(1400);
            m_anim->start();
        }
    } else {
        m_anim->stop();
    }
}

void IndeterminateProgress::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    syncAnimation();
}

void IndeterminateProgress::hideEvent(QHideEvent *event)
{
    QWidget::hideEvent(event);
    m_anim->stop();
}

void IndeterminateProgress::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const qreal radius = height() / 2.0;
    const QRectF track = QRectF(0, 0, width(), height());
    QPainterPath trackPath;
    trackPath.addRoundedRect(track, radius, radius);
    painter.fillPath(trackPath, c.border);
    const qreal segment = qMin(qreal(150.0), qMax(qreal(36.0), width() * 0.5));
    qreal x = (width() - segment) / 2.0;
    if (Motion::enabled() && m_running) {
        x = -segment + m_phase * (width() + segment);
    }
    painter.save();
    painter.setClipPath(trackPath);
    QPainterPath segmentPath;
    segmentPath.addRoundedRect(QRectF(x, 0, segment, height()), radius, radius);
    painter.fillPath(segmentPath, c.accent);
    painter.restore();
}

Badge::Badge(const QString &text, QWidget *parent)
    : QWidget(parent)
    , m_text(text)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedSize(Theme::Metrics::badgeSize, Theme::Metrics::badgeSize);
    setAttribute(Qt::WA_TransparentForMouseEvents);
}

void Badge::setText(const QString &text)
{
    m_text = text;
    update();
}

QSize Badge::sizeHint() const
{
    return QSize(Theme::Metrics::badgeSize, Theme::Metrics::badgeSize);
}

void Badge::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::FontChange || event->type() == QEvent::PaletteChange
        || event->type() == QEvent::LayoutDirectionChange) {
        update();
    }
}

void Badge::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    painter.setPen(Qt::NoPen);
    painter.setBrush(c.accent);
    painter.drawEllipse(QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5));
    QFont f = Theme::font(Theme::FontRole::Caption);
    f.setWeight(QFont::DemiBold);
    f.setPixelSize(12);
    painter.setFont(f);
    painter.setPen(c.accentText);
    painter.drawText(rect(), Qt::AlignCenter, m_text);
}

StatusPill::StatusPill(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedHeight(30);
    m_anim = new QPropertyAnimation(this, "morph", this);
    m_anim->setEasingCurve(Motion::outCubic());
    setFixedSize(sizeHint());
}

QSize StatusPill::sizeHint() const
{
    const QFontMetricsF fm(Theme::font(Theme::FontRole::Metric));
    const int width = 12 + 8 + 6 + qCeil(fm.horizontalAdvance(m_text)) + 12;
    return QSize(qMax(64, width), 30);
}

void StatusPill::setMorph(qreal value)
{
    m_morph = value;
    update();
}

void StatusPill::animateMorph()
{
    m_anim->stop();
    if (!Motion::enabled()) {
        setMorph(1.0);
        return;
    }
    m_anim->setDuration(160);
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);
    m_anim->start();
}

void StatusPill::setStatus(const QString &state, const QString &text)
{
    Theme::Tone tone = Theme::Tone::Muted;
    if (state == QStringLiteral("ready")) tone = Theme::Tone::Success;
    else if (state == QStringLiteral("streaming")) tone = Theme::Tone::Accent;
    else if (state == QStringLiteral("stopped")) tone = Theme::Tone::Danger;
    const Theme::ToneColors target = Theme::tone(tone);
    const Theme::ToneColors current = {
        mixColor(m_fromDot, m_toDot, m_morph),
        mixColor(m_fromSoft, m_toSoft, m_morph),
        mixColor(m_fromBorder, m_toBorder, m_morph)
    };
    const bool first = m_state.isEmpty();
    if (first) {
        m_fromDot = m_toDot = target.base;
        m_fromSoft = m_toSoft = target.soft;
        m_fromBorder = m_toBorder = target.border;
        m_morph = 1.0;
        m_anim->stop();
    } else {
        m_fromDot = current.base;
        m_fromSoft = current.soft;
        m_fromBorder = current.border;
        m_toDot = target.base;
        m_toSoft = target.soft;
        m_toBorder = target.border;
        m_morph = 0.0;
        m_anim->stop();
    }
    m_state = state;
    m_text = text;
    setFixedSize(sizeHint());
    updateGeometry();
    if (!first) animateMorph();
    else update();
}

bool StatusPill::event(QEvent *event)
{
    if (event->type() == QEvent::FontChange || event->type() == QEvent::LanguageChange
        || event->type() == QEvent::LayoutDirectionChange || event->type() == QEvent::PaletteChange) {
        setFixedSize(sizeHint());
        update();
    }
    return QWidget::event(event);
}

void StatusPill::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const qreal t = qBound<qreal>(0.0, m_morph, 1.0);
    const QColor soft = mixColor(m_fromSoft, m_toSoft, t);
    const QColor border = mixColor(m_fromBorder, m_toBorder, t);
    const QColor dot = mixColor(m_fromDot, m_toDot, t);
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, 15.0, 15.0);
    painter.fillPath(path, soft);
    painter.setPen(QPen(border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    const qreal dotCenterX = rtl ? width() - 16.0 : 16.0;
    painter.setPen(Qt::NoPen);
    painter.setBrush(dot);
    painter.drawEllipse(QPointF(dotCenterX, height() / 2.0), 4.0, 4.0);
    QFont f = Theme::font(Theme::FontRole::Metric);
    f.setPixelSize(12);
    painter.setFont(f);
    painter.setPen(dot);
    const QRectF textRect = rtl
        ? QRectF(12.0, 0, width() - 12.0 - 8.0 - 6.0 - 12.0, height())
        : QRectF(12.0 + 8.0 + 6.0, 0, width() - 12.0 - 8.0 - 6.0 - 12.0, height());
    painter.drawText(textRect, (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter, m_text);
}

PageHeader::PageHeader(QWidget *parent)
    : QWidget(parent)
{
    auto *outer = new QHBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(24);
    auto *left = new QVBoxLayout;
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(6);
    m_title = new QLabel(this);
    m_title->setProperty("themeFont", int(Theme::FontRole::PageHeader));
    m_title->setFont(Theme::font(Theme::FontRole::PageHeader));
    m_title->setTextFormat(Qt::PlainText);
    m_subtitle = new QLabel(this);
    m_subtitle->setProperty("themeFont", int(Theme::FontRole::Body));
    m_subtitle->setFont(Theme::font(Theme::FontRole::Body));
    m_subtitle->setObjectName(QStringLiteral("Muted"));
    m_subtitle->setWordWrap(true);
    m_subtitle->setTextFormat(Qt::PlainText);
    left->addWidget(m_title);
    left->addWidget(m_subtitle);
    outer->addLayout(left, 1);

    auto *metrics = new QWidget(this);
    metrics->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    m_metricsLayout = new QHBoxLayout(metrics);
    m_metricsLayout->setContentsMargins(0, 0, 0, 0);
    m_metricsLayout->setSpacing(24);
    outer->addWidget(metrics, 0, Qt::AlignVCenter);
}

void PageHeader::setTitle(const QString &title)
{
    m_title->setText(title);
}

void PageHeader::setSubtitle(const QString &subtitle)
{
    m_subtitle->setText(subtitle);
}

QString PageHeader::title() const
{
    return m_title->text();
}

PageHeader::Metric PageHeader::addMetric(const QString &caption)
{
    auto *widget = new QWidget(this);
    auto *layout = new QVBoxLayout(widget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);
    auto *captionLabel = new QLabel(caption, widget);
    captionLabel->setProperty("themeFont", int(Theme::FontRole::Caption));
    captionLabel->setFont(Theme::font(Theme::FontRole::Caption));
    captionLabel->setObjectName(QStringLiteral("Caption"));
    captionLabel->setTextFormat(Qt::PlainText);
    auto *value = new QLabel(QStringLiteral("-"), widget);
    value->setProperty("themeFont", int(Theme::FontRole::Metric));
    value->setFont(Theme::tabular(Theme::font(Theme::FontRole::Metric)));
    value->setObjectName(QStringLiteral("Value"));
    value->setTextFormat(Qt::PlainText);
    layout->addWidget(captionLabel);
    layout->addWidget(value);
    m_metricsLayout->addWidget(widget, 0, Qt::AlignTop);
    return {widget, captionLabel, value};
}

void PageHeader::setMetric(const Metric &metric, const QString &value, Theme::Tone tone)
{
    if (!metric.value) return;
    metric.value->setText(value);
    setLabelColor(metric.value, Theme::tone(tone).base);
}

PageScroll::PageScroll(QWidget *parent)
    : QScrollArea(parent)
{
    setFrameShape(QFrame::NoFrame);
    setWidgetResizable(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setAutoFillBackground(false);
    viewport()->setAutoFillBackground(false);

    auto *wrapper = new QWidget;
    wrapper->setObjectName(QStringLiteral("PageSurface"));
    auto *outer = new QHBoxLayout(wrapper);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);
    m_content = new QWidget(wrapper);
    m_layout = new QVBoxLayout(m_content);
    m_layout->setContentsMargins(m_gutter, Theme::Metrics::contentTop, m_gutter,
                                 Theme::Metrics::contentBottom);
    m_layout->setSpacing(Theme::Metrics::cardGap);
    outer->addStretch(1);
    outer->addWidget(m_content, 0, Qt::AlignTop);
    outer->addStretch(1);
    setWidget(wrapper);
    wrapper->installEventFilter(this);
    viewport()->installEventFilter(this);
    updateColumnWidth();
}

void PageScroll::setGutter(int gutter)
{
    m_gutter = gutter;
    m_layout->setContentsMargins(m_gutter, Theme::Metrics::contentTop, m_gutter,
                                 Theme::Metrics::contentBottom);
    updateColumnWidth();
}

void PageScroll::setMaxContentWidth(int width)
{
    m_maxWidth = width;
    updateColumnWidth();
}

void PageScroll::updateColumnWidth()
{
    if (!m_content) return;
    const int viewportWidth = viewport()->width();
    if (viewportWidth <= 0) return;
    m_content->setFixedWidth(qMin(m_maxWidth, viewportWidth));
}

bool PageScroll::eventFilter(QObject *watched, QEvent *event)
{
    if ((watched == viewport() || watched == widget()) && event->type() == QEvent::Resize) {
        updateColumnWidth();
    }
    return QScrollArea::eventFilter(watched, event);
}

ResponsiveColumns::ResponsiveColumns(int columns, QWidget *parent)
    : QWidget(parent)
    , m_maxColumns(qMax(1, columns))
{
    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(0, 0, 0, 0);
    m_grid->setHorizontalSpacing(m_gap);
    m_grid->setVerticalSpacing(m_gap);
}

void ResponsiveColumns::addWidget(QWidget *widget, int weight)
{
    if (!widget) return;
    m_widgets.append(widget);
    m_weights.append(qMax(1, weight));
    widget->setParent(this);
    relayout((width() > 0 && width() < m_breakpoint) ? 1 : m_maxColumns);
}

void ResponsiveColumns::setBreakpoint(int width)
{
    m_breakpoint = width;
    relayout((this->width() > 0 && this->width() < m_breakpoint) ? 1 : m_maxColumns);
}

void ResponsiveColumns::setGap(int gap)
{
    m_gap = gap;
    m_grid->setHorizontalSpacing(gap);
    m_grid->setVerticalSpacing(gap);
}

void ResponsiveColumns::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const int columns = event->size().width() < m_breakpoint ? 1 : m_maxColumns;
    relayout(columns);
}

void ResponsiveColumns::relayout(int columns)
{
    if (m_relayouting) return;
    if (columns == m_activeColumns && m_grid->count() == m_widgets.size()) {
        return;
    }
    m_relayouting = true;
    const int previous = m_activeColumns;
    while (QLayoutItem *item = m_grid->takeAt(0)) {
        delete item;
    }
    for (int i = 0; i < m_grid->columnCount(); ++i) {
        m_grid->setColumnStretch(i, 0);
    }
    for (int i = 0; i < m_grid->rowCount(); ++i) {
        m_grid->setRowStretch(i, 0);
    }
    if (columns >= 2) {
        int row = 0;
        for (int i = 0; i < m_widgets.size(); ++i) {
            const int col = i % m_maxColumns;
            if (col == 0 && i > 0) ++row;
            m_grid->addWidget(m_widgets[i], row, col);
            m_grid->setColumnStretch(col, m_weights[i]);
        }
    } else {
        for (int i = 0; i < m_widgets.size(); ++i) {
            m_grid->addWidget(m_widgets[i], i, 0);
        }
        m_grid->setColumnStretch(0, 1);
    }
    m_activeColumns = columns;
    m_relayouting = false;
    if (previous != columns) emit columnsChanged(columns);
}

NavTabs::NavTabs(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedHeight(42);
    m_anim = new QVariantAnimation(this);
    m_anim->setDuration(180);
    m_anim->setEasingCurve(Motion::outCubic());
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
        m_indicator = value.toRectF();
        update();
    });
}

void NavTabs::addTab(const QString &text, Theme::Glyph glyph)
{
    m_tabs.append({text, glyph});
    setFixedWidth(sizeHint().width());
    if (m_tabs.size() == 1) {
        const QList<QRectF> rects = tabRects();
        if (!rects.isEmpty()) m_indicator = rects.first();
    }
    updateGeometry();
    update();
}

void NavTabs::setTabText(int index, const QString &text)
{
    if (index < 0 || index >= m_tabs.size()) return;
    m_tabs[index].text = text;
    setFixedWidth(sizeHint().width());
    if (m_anim->state() != QAbstractAnimation::Running) {
        const QList<QRectF> rects = tabRects();
        if (index < rects.size() && index == m_current) m_indicator = rects.at(index);
    }
    updateGeometry();
    update();
}

void NavTabs::setTabGlyph(int index, Theme::Glyph glyph)
{
    if (index < 0 || index >= m_tabs.size()) return;
    m_tabs[index].glyph = glyph;
    setFixedWidth(sizeHint().width());
    update();
}

QList<QRectF> NavTabs::tabRects() const
{
    QList<QRectF> rects;
    if (m_tabs.isEmpty()) return rects;
    const QFont f = Theme::font(Theme::FontRole::Tab);
    const QFontMetricsF fm(f);
    const qreal padding = 14.0;
    const qreal icon = Theme::Metrics::tabIconSize;
    const qreal gap = 8.0;
    QList<qreal> widths;
    qreal total = 8.0;
    for (const Tab &tab : m_tabs) {
        const qreal w = padding * 2.0 + icon + gap + fm.horizontalAdvance(tab.text);
        widths.append(w);
        total += w;
    }
    const qreal available = qMax(total, qreal(width()));
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    qreal cursor = rtl ? available - Theme::Metrics::navInset : Theme::Metrics::navInset;
    for (int i = 0; i < m_tabs.size(); ++i) {
        const qreal w = widths.at(i);
        if (rtl) {
            cursor -= w;
            rects.append(QRectF(cursor, Theme::Metrics::navInset, w,
                                Theme::Metrics::tabHeight));
        } else {
            rects.append(QRectF(cursor, Theme::Metrics::navInset, w,
                                Theme::Metrics::tabHeight));
            cursor += w;
        }
    }
    return rects;
}

QSize NavTabs::sizeHint() const
{
    const QFontMetricsF fm(Theme::font(Theme::FontRole::Tab));
    qreal total = 8.0;
    for (const Tab &tab : m_tabs) {
        total += 28.0 + Theme::Metrics::tabIconSize + 8.0 + fm.horizontalAdvance(tab.text);
    }
    return QSize(qCeil(total), 42);
}

int NavTabs::tabAt(const QPointF &position) const
{
    const QList<QRectF> rects = tabRects();
    for (int i = 0; i < rects.size(); ++i) {
        if (rects.at(i).contains(position)) return i;
    }
    return -1;
}

void NavTabs::animateIndicator()
{
    const QList<QRectF> rects = tabRects();
    if (m_current >= 0 && m_current < rects.size()) {
        m_indicator = rects.at(m_current);
    }
    update();
}

void NavTabs::setCurrentIndex(int index)
{
    if (index < 0 || index >= m_tabs.size() || index == m_current) return;
    const QList<QRectF> rects = tabRects();
    const QRectF previous = (m_current >= 0 && m_current < rects.size())
        ? rects.at(m_current) : m_indicator;
    const int old = m_current;
    m_current = index;
    const QRectF target = rects.at(index);
    if (!Motion::enabled() || !isVisible() || previous.isNull()) {
        m_anim->stop();
        m_indicator = target;
    } else {
        m_anim->stop();
        m_indicator = previous;
        m_anim->setStartValue(previous);
        m_anim->setEndValue(target);
        m_anim->setDuration(Motion::normal());
        m_anim->start();
    }
    update();
    if (old != index) emit currentChanged(index);
}

void NavTabs::refresh()
{
    setFixedWidth(sizeHint().width());
    const QList<QRectF> rects = tabRects();
    if (m_current >= 0 && m_current < rects.size()) m_indicator = rects.at(m_current);
    updateGeometry();
    update();
}

void NavTabs::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const QList<QRectF> rects = tabRects();
    if (m_current >= 0 && m_current < rects.size()
        && m_anim->state() != QAbstractAnimation::Running) {
        m_indicator = rects.at(m_current);
    }
}

void NavTabs::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const QRectF container = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath containerPath;
    containerPath.addRoundedRect(container, Theme::Radius::nav, Theme::Radius::nav);
    painter.fillPath(containerPath, c.surface);
    painter.setPen(QPen(c.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(containerPath);

    const QList<QRectF> rects = tabRects();
    QRectF indicator = m_indicator;
    if (indicator.isNull() && m_current >= 0 && m_current < rects.size()) {
        indicator = rects.at(m_current);
    }
    if (!indicator.isNull()) {
        QPainterPath indicatorPath;
        indicatorPath.addRoundedRect(indicator, Theme::Radius::small, Theme::Radius::small);
        painter.fillPath(indicatorPath, c.accent);
    }

    const QFont f = Theme::font(Theme::FontRole::Tab);
    const QFontMetricsF fm(f);
    painter.setFont(f);
    const qreal iconSize = Theme::Metrics::tabIconSize;
    const qreal gap = 8.0;
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    for (int i = 0; i < m_tabs.size() && i < rects.size(); ++i) {
        const Tab &tab = m_tabs.at(i);
        const QRectF r = rects.at(i);
        const bool selected = i == m_current;
        const QColor color = selected ? c.accentText : (i == m_hover ? c.text : c.muted);
        const qreal textWidth = fm.horizontalAdvance(tab.text);
        const qreal content = iconSize + gap + textWidth;
        const qreal left = r.center().x() - content / 2.0;
        QRectF iconRect;
        QRectF textRect;
        if (rtl) {
            textRect = QRectF(left, r.top(), textWidth, r.height());
            iconRect = QRectF(left + textWidth + gap, r.center().y() - iconSize / 2.0,
                              iconSize, iconSize);
        } else {
            iconRect = QRectF(left, r.center().y() - iconSize / 2.0, iconSize, iconSize);
            textRect = QRectF(left + iconSize + gap, r.top(), textWidth + 2.0, r.height());
        }
        Theme::paintGlyph(&painter, tab.glyph, iconRect, color);
        painter.setPen(color);
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, tab.text);
    }
    if (hasFocus()) {
        painter.setPen(QPen(c.focusRing, 1.2));
        painter.setBrush(Qt::NoBrush);
        painter.drawRoundedRect(container.adjusted(1.0, 1.0, -1.0, -1.0),
                                Theme::Radius::nav - 1.0, Theme::Radius::nav - 1.0);
    }
}

void NavTabs::mousePressEvent(QMouseEvent *event)
{
    const int index = tabAt(event->position());
    if (index >= 0) {
        setFocus(Qt::MouseFocusReason);
        setCurrentIndex(index);
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void NavTabs::mouseMoveEvent(QMouseEvent *event)
{
    const int index = tabAt(event->position());
    if (index != m_hover) {
        m_hover = index;
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void NavTabs::leaveEvent(QEvent *event)
{
    QWidget::leaveEvent(event);
    if (m_hover != -1) {
        m_hover = -1;
        update();
    }
}

void NavTabs::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_Right) {
        int next = m_current;
        if (event->key() == Qt::Key_Left) next = m_current - 1;
        else next = m_current + 1;
        if (next < 0) next = m_tabs.size() - 1;
        if (next >= m_tabs.size()) next = 0;
        setCurrentIndex(next);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Home) {
        setCurrentIndex(0);
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_End) {
        setCurrentIndex(m_tabs.size() - 1);
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

void NavTabs::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::LayoutDirectionChange || event->type() == QEvent::LanguageChange
        || event->type() == QEvent::FontChange || event->type() == QEvent::PaletteChange) {
        setFixedWidth(sizeHint().width());
        const QList<QRectF> rects = tabRects();
        if (m_current >= 0 && m_current < rects.size()) m_indicator = rects.at(m_current);
        update();
    }
}

void NavTabs::focusInEvent(QFocusEvent *event)
{
    QWidget::focusInEvent(event);
    update();
}

void NavTabs::focusOutEvent(QFocusEvent *event)
{
    QWidget::focusOutEvent(event);
    update();
}

PageStack::PageStack(QWidget *parent)
    : QStackedWidget(parent)
{
}

void PageStack::addPage(QWidget *page)
{
    addWidget(page);
}

void PageStack::setCurrentPage(int index, int direction)
{
    if (index < 0 || index >= count() || index == currentIndex()) return;
    if (!Motion::enabled() || !isVisible() || currentWidget() == nullptr) {
        setCurrentIndex(index);
        return;
    }
    const QPixmap snapshot = currentWidget()->grab();
    setCurrentIndex(index);
    if (snapshot.isNull()) return;
    auto *overlay = new QLabel(this);
    overlay->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    overlay->setPixmap(snapshot);
    overlay->setGeometry(rect());
    overlay->raise();
    auto *effect = new QGraphicsOpacityEffect(overlay);
    overlay->setGraphicsEffect(effect);
    effect->setOpacity(1.0);
    auto *anim = new QPropertyAnimation(effect, "opacity", overlay);
    anim->setDuration(Motion::normal());
    anim->setStartValue(1.0);
    anim->setEndValue(0.0);
    anim->setEasingCurve(Motion::outCubic());
    connect(anim, &QPropertyAnimation::finished, overlay, &QObject::deleteLater);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    if (direction != 0) {
        const bool rtl = layoutDirection() == Qt::RightToLeft;
        const int sign = (direction > 0 ? -1 : 1) * (rtl ? -1 : 1);
        auto *slide = new QPropertyAnimation(overlay, "pos", overlay);
        slide->setDuration(Motion::normal());
        slide->setStartValue(QPoint(0, 0));
        slide->setEndValue(QPoint(sign * 8, 0));
        slide->setEasingCurve(Motion::outCubic());
        slide->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

ToastHost::ToastHost(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    hide();
    m_anim = new QPropertyAnimation(this, "appearance", this);
    m_anim->setEasingCurve(Motion::outCubic());
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, &ToastHost::fadeOut);
    connect(m_anim, &QPropertyAnimation::finished, this, [this]() {
        if (m_hiding && m_appearance <= 0.01) {
            hide();
            m_hiding = false;
        }
    });
}

void ToastHost::setAppearance(qreal value)
{
    m_appearance = value;
    update();
}

QSize ToastHost::sizeHint() const
{
    const QFontMetricsF fm(Theme::font(Theme::FontRole::Body));
    const int width = qBound(200, qCeil(fm.horizontalAdvance(m_text)) + 68, 660);
    return QSize(width, 44);
}

void ToastHost::showMessage(const QString &text, Theme::Tone tone)
{
    m_text = text;
    m_tone = tone;
    m_hiding = false;
    m_anim->stop();
    m_timer->stop();
    if (m_text.isEmpty()) {
        hide();
        return;
    }
    place();
    setToolTip(text);
    show();
    raise();
    if (!Motion::enabled()) {
        setAppearance(1.0);
    } else {
        m_anim->setDuration(160);
        m_anim->setStartValue(m_appearance);
        m_anim->setEndValue(1.0);
        m_anim->start();
    }
    m_timer->start(3500);
}

void ToastHost::fadeOut()
{
    if (!Motion::enabled()) {
        hide();
        return;
    }
    m_hiding = true;
    m_anim->stop();
    m_anim->setDuration(140);
    m_anim->setStartValue(m_appearance);
    m_anim->setEndValue(0.0);
    m_anim->start();
}

void ToastHost::place()
{
    QWidget *host = parentWidget();
    if (!host) return;
    const QSize size = sizeHint();
    const int x = (host->width() - size.width()) / 2;
    const int y = host->height() - Theme::Metrics::statusBarHeight - 16 - size.height();
    setGeometry(x, qMax(0, y), size.width(), size.height());
}

void ToastHost::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setOpacity(qBound<qreal>(0.0, m_appearance, 1.0));
    const Theme::Colors &c = Theme::colors();
    const QRectF rect = QRectF(this->rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPainterPath path;
    path.addRoundedRect(rect, 12.0, 12.0);
    painter.fillPath(path, c.surface);
    painter.setPen(QPen(c.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    const Theme::ToneColors tone = Theme::tone(m_tone);
    Theme::paintGlyph(&painter, m_tone == Theme::Tone::Danger ? Theme::Glyph::Error
                       : m_tone == Theme::Tone::Warning ? Theme::Glyph::Warning
                       : m_tone == Theme::Tone::Success ? Theme::Glyph::Check
                                                        : Theme::Glyph::Info,
                      QRectF(14, (height() - 18) / 2.0, 18, 18), tone.base);
    QFont f = Theme::font(Theme::FontRole::Body);
    f.setPixelSize(13);
    painter.setFont(f);
    painter.setPen(c.text);
    const QFontMetricsF fm(f);
    const QRectF textRect(42, 0, width() - 42 - 14, height());
    painter.drawText(textRect, Qt::AlignLeading | Qt::AlignVCenter,
                     fm.elidedText(m_text, Qt::ElideRight, textRect.width()));
}

AboutDialog::AboutDialog(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_TransparentForMouseEvents, false);
    hide();
    m_close = new OrbiButton(QString(), Theme::Glyph::Count, QStringLiteral("primary"), false,
                             this);
    connect(m_close, &QAbstractButton::clicked, this, &AboutDialog::closeDialog);
    m_anim = new QPropertyAnimation(this, "appearance", this);
    m_anim->setEasingCurve(Motion::outCubic());
    connect(m_anim, &QPropertyAnimation::finished, this, [this]() {
        if (!m_open) hide();
    });
}

void AboutDialog::setAppearance(qreal value)
{
    m_appearance = value;
    update();
}

QRectF AboutDialog::cardRect() const
{
    const QSize card(440, 320);
    return QRectF((width() - card.width()) / 2.0, (height() - card.height()) / 2.0,
                  card.width(), card.height());
}

QRectF AboutDialog::linkRect() const
{
    const QRectF card = cardRect();
    return QRectF(card.left() + 40, card.top() + 226, card.width() - 80, 24);
}

void AboutDialog::present()
{
    if (parentWidget()) {
        setGeometry(parentWidget()->rect());
    }
    m_open = true;
    m_close->setText(I18n::instance().t(QStringLiteral("close")));
    resizeEvent(nullptr);
    show();
    raise();
    setFocus(Qt::OtherFocusReason);
    m_anim->stop();
    if (!Motion::enabled()) {
        setAppearance(1.0);
    } else {
        setAppearance(0.0);
        m_anim->setDuration(180);
        m_anim->setStartValue(0.0);
        m_anim->setEndValue(1.0);
        m_anim->start();
    }
}

void AboutDialog::closeDialog()
{
    m_open = false;
    if (!Motion::enabled()) {
        hide();
        return;
    }
    m_anim->stop();
    m_anim->setDuration(140);
    m_anim->setStartValue(m_appearance);
    m_anim->setEndValue(0.0);
    m_anim->start();
}

void AboutDialog::resizeEvent(QResizeEvent *event)
{
    if (event) QWidget::resizeEvent(event);
    if (m_close) {
        m_close->setText(I18n::instance().t(QStringLiteral("close")));
        const QSize hint = m_close->sizeHint();
        const QRectF card = cardRect();
        m_close->setGeometry(qRound(card.center().x() - hint.width() / 2.0),
                             qRound(card.bottom() - 30.0 - hint.height()),
                             hint.width(), hint.height());
    }
}

void AboutDialog::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        closeDialog();
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

void AboutDialog::mousePressEvent(QMouseEvent *event)
{
    if (linkRect().contains(event->position())) {
        QDesktopServices::openUrl(QUrl(QStringLiteral("https://github.com/shadow-x78/orbiscreen")));
        return;
    }
    if (!cardRect().contains(event->position())) {
        closeDialog();
    }
}

void AboutDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Colors &c = Theme::colors();
    const qreal opacity = qBound<qreal>(0.0, m_appearance, 1.0);
    QColor scrim = c.scrim;
    scrim.setAlphaF(scrim.alphaF() * opacity);
    painter.fillRect(rect(), scrim);
    const QRectF baseCard = cardRect();
    const qreal scale = 0.97 + 0.03 * opacity;
    const QRectF card(baseCard.center().x() - baseCard.width() * scale / 2.0,
                      baseCard.center().y() - baseCard.height() * scale / 2.0,
                      baseCard.width() * scale, baseCard.height() * scale);
    painter.setOpacity(opacity);
    QPainterPath path;
    path.addRoundedRect(card, Theme::Radius::card, Theme::Radius::card);
    painter.fillPath(path, c.surface);
    painter.setPen(QPen(c.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
    const QPixmap mark = Theme::mark(64, devicePixelRatioF());
    painter.drawPixmap(QPointF(card.center().x() - 32, card.top() + 28), mark);
    QFont titleFont = Theme::font(Theme::FontRole::AppTitle);
    titleFont.setPixelSize(22);
    painter.setFont(titleFont);
    painter.setPen(c.text);
    painter.drawText(QRectF(card.left() + 24, card.top() + 100, card.width() - 48, 30),
                     Qt::AlignCenter, QStringLiteral("Orbiscreen"));
    QFont versionFont = Theme::mono(12, true);
    painter.setFont(versionFont);
    painter.setPen(c.muted);
    painter.drawText(QRectF(card.left() + 24, card.top() + 132, card.width() - 48, 20),
                     Qt::AlignCenter, QStringLiteral("v%1").arg(QApplication::applicationVersion()));
    QFont bodyFont = Theme::font(Theme::FontRole::Body);
    bodyFont.setPixelSize(13);
    painter.setFont(bodyFont);
    painter.setPen(c.muted);
    QTextOption option;
    option.setAlignment(Qt::AlignHCenter);
    option.setWrapMode(QTextOption::WordWrap);
    painter.drawText(QRectF(card.left() + 32, card.top() + 164, card.width() - 64, 52),
                     I18n::instance().t(QStringLiteral("aboutDescription")), option);
    const QRectF link = linkRect();
    painter.setFont(Theme::font(Theme::FontRole::Mono));
    painter.setPen(c.accent);
    QFont linkFont = Theme::mono(12, true);
    painter.setFont(linkFont);
    painter.drawText(link, Qt::AlignCenter, QStringLiteral("github.com/shadow-x78/orbiscreen"));
}

OrbiMenu::OrbiMenu(QWidget *parent)
    : QMenu(parent)
{
    setAttribute(Qt::WA_TranslucentBackground, true);
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
}

void OrbiMenu::showEvent(QShowEvent *event)
{
    QMenu::showEvent(event);
    if (Motion::enabled()) {
        setWindowOpacity(0.0);
        auto *anim = new QPropertyAnimation(this, "windowOpacity", this);
        anim->setDuration(Motion::fast());
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
        anim->setEasingCurve(Motion::outCubic());
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

Card *card(Theme::Glyph glyph, const QString &title, QWidget *parent)
{
    return new Card(glyph, title, parent);
}

QLabel *label(const QString &text, const QString &role, bool wrap)
{
    auto *widget = new QLabel(text);
    widget->setTextFormat(Qt::PlainText);
    widget->setWordWrap(wrap);
    if (role == QStringLiteral("Muted")) {
        widget->setProperty("themeFont", int(Theme::FontRole::Body));
        widget->setFont(Theme::font(Theme::FontRole::Body));
        widget->setObjectName(QStringLiteral("Muted"));
    } else if (role == QStringLiteral("Small")) {
        widget->setProperty("themeFont", int(Theme::FontRole::BodySmall));
        widget->setFont(Theme::font(Theme::FontRole::BodySmall));
        widget->setObjectName(QStringLiteral("Muted"));
    } else if (role == QStringLiteral("Caption")) {
        widget->setProperty("themeFont", int(Theme::FontRole::Caption));
        widget->setFont(Theme::font(Theme::FontRole::Caption));
        widget->setObjectName(QStringLiteral("Caption"));
    } else if (role == QStringLiteral("Value")) {
        widget->setProperty("themeFont", int(Theme::FontRole::Label));
        widget->setFont(Theme::font(Theme::FontRole::Label));
        widget->setObjectName(QStringLiteral("Value"));
    } else if (role == QStringLiteral("CardTitle")) {
        widget->setProperty("themeFont", int(Theme::FontRole::SectionTitle));
        widget->setFont(Theme::font(Theme::FontRole::SectionTitle));
        widget->setObjectName(QStringLiteral("CardTitle"));
    } else if (role == QStringLiteral("Mono")) {
        widget->setProperty("themeFont", int(Theme::FontRole::Mono));
        widget->setFont(Theme::mono(12));
        widget->setObjectName(QStringLiteral("Value"));
    } else if (role == QStringLiteral("BodyStrong")) {
        widget->setProperty("themeFont", int(Theme::FontRole::Label));
        widget->setFont(Theme::font(Theme::FontRole::Label));
    } else {
        widget->setProperty("themeFont", int(Theme::FontRole::Body));
        widget->setFont(Theme::font(Theme::FontRole::Body));
    }
    return widget;
}

QLabel *caption(const QString &text, bool wrap)
{
    return label(text, QStringLiteral("Caption"), wrap);
}

QLabel *headline(const QString &text, bool wrap)
{
    auto *widget = new QLabel(text);
    widget->setTextFormat(Qt::PlainText);
    widget->setWordWrap(wrap);
    widget->setFont(Theme::font(Theme::FontRole::Headline));
    return widget;
}

QLabel *valueLabel(bool leadingEdge)
{
    auto *widget = label(QString(), QStringLiteral("Value"));
    widget->setAlignment((leadingEdge ? Qt::AlignLeading : Qt::AlignTrailing)
                         | Qt::AlignVCenter);
    return widget;
}

OrbiButton *button(const QString &text, const QString &variant)
{
    return new OrbiButton(text, Theme::Glyph::Count,
                          variant.isEmpty() ? QStringLiteral("secondary") : variant);
}

OrbiButton *button(const QString &text, Theme::Glyph glyph, const QString &variant)
{
    return new OrbiButton(text, glyph,
                          variant.isEmpty() ? QStringLiteral("secondary") : variant);
}

OrbiButton *iconButton(Theme::Glyph glyph, const QString &tooltip, int glyphSize)
{
    Q_UNUSED(glyphSize);
    auto *widget = new OrbiButton(QString(), glyph, QStringLiteral("ghost"), false);
    widget->setToolTip(tooltip);
    widget->setAccessibleName(tooltip);
    return widget;
}

Select *comboBox()
{
    return new Select;
}

Switch *toggle(bool checked)
{
    return new Switch(checked);
}

Badge *stepBadge(const QString &text, QWidget *parent)
{
    return new Badge(text, parent);
}

QFrame *divider()
{
    auto *line = new QFrame;
    line->setFixedHeight(1);
    line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    line->setStyleSheet(QStringLiteral("background: %1; border: none;")
                            .arg(Theme::colors().border.name()));
    return line;
}

QFrame *separator(bool vertical)
{
    auto *line = new QFrame;
    if (vertical) {
        line->setFixedWidth(1);
        line->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    } else {
        line->setFixedHeight(1);
        line->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    line->setStyleSheet(QStringLiteral("background: %1; border: none;")
                            .arg(Theme::colors().border.name()));
    return line;
}

void revealWidget(QWidget *widget, int delayMs, int durationMs)
{
    if (!widget) return;
    if (!Motion::enabled() || widget->graphicsEffect() != nullptr) {
        widget->show();
        return;
    }
    auto *effect = new QGraphicsOpacityEffect(widget);
    effect->setOpacity(0.0);
    widget->setGraphicsEffect(effect);
    const auto start = [widget, effect, durationMs]() {
        if (!widget || !effect) return;
        auto *anim = new QPropertyAnimation(effect, "opacity", widget);
        anim->setDuration(Motion::duration(durationMs));
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
        anim->setEasingCurve(Motion::outCubic());
        QObject::connect(anim, &QPropertyAnimation::finished, widget, [widget]() {
            if (widget->graphicsEffect() != nullptr) {
                widget->setGraphicsEffect(nullptr);
            }
        });
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    };
    if (delayMs > 0 && Motion::enabled()) {
        QTimer::singleShot(delayMs, widget, start);
    } else {
        start();
    }
}

void setWidgetOpacity(QWidget *widget, qreal target, int durationMs)
{
    if (!widget) return;
    QGraphicsOpacityEffect *effect =
        qobject_cast<QGraphicsOpacityEffect *>(widget->graphicsEffect());
    if (!effect) {
        if (widget->graphicsEffect() != nullptr) return;
        effect = new QGraphicsOpacityEffect(widget);
        effect->setOpacity(target);
        widget->setGraphicsEffect(effect);
        return;
    }
    if (!Motion::enabled()) {
        effect->setOpacity(target);
        return;
    }
    auto *anim = new QPropertyAnimation(effect, "opacity", widget);
    anim->setDuration(Motion::duration(durationMs));
    anim->setStartValue(effect->opacity());
    anim->setEndValue(target);
    anim->setEasingCurve(Motion::outCubic());
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void repolish(QWidget *widget)
{
    if (!widget) return;
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

}
