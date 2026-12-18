// Orbiscreen - Qt GUI theme helpers (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "theme.h"

#include "designicons.h"

#include "i18n.h"

#include <QApplication>
#include <QEvent>
#include <QFontDatabase>
#include <QIconEngine>
#include <QPainter>
#include <QPainterPath>
#include <QPalette>
#include <QStyle>
#include <QStyleFactory>
#include <QTimer>
#include <QWidget>
#include <QtMath>

namespace {

Theme::Colors g_colors;
bool g_ready = false;
bool g_applying = false;
bool g_fontsLoaded = false;
QString g_uiFamily = QStringLiteral("Inter");
QString g_arFamily = QStringLiteral("Vazirmatn");
QString g_monoFamily = QStringLiteral("Source Code Pro");

Theme::Colors detectColors(const QColor &window)
{
    bool dark = window.lightness() < 140;
    const QString forced = qEnvironmentVariable("ORBISCREEN_THEME").toLower();
    if (forced == QStringLiteral("dark")) {
        dark = true;
    } else if (forced == QStringLiteral("light")) {
        dark = false;
    }
    Theme::Colors c;
    c.dark = dark;
    if (dark) {
        c.background = QColor(QStringLiteral("#0E1116"));
        c.surface = QColor(QStringLiteral("#151A21"));
        c.surfaceAlt = QColor(QStringLiteral("#1B222B"));
        c.surfaceHover = QColor(QStringLiteral("#232C38"));
        c.border = QColor(QStringLiteral("#252D38"));
        c.borderStrong = QColor(QStringLiteral("#333D4B"));
        c.text = QColor(QStringLiteral("#E8EDF5"));
        c.muted = QColor(QStringLiteral("#93A0B4"));
        c.accent = QColor(QStringLiteral("#4C8DFF"));
        c.accentHover = QColor(QStringLiteral("#6CA1FF"));
        c.accentPress = QColor(QStringLiteral("#3E7FF0"));
        c.accentText = QColor(QStringLiteral("#0B1220"));
        c.brand = QColor(QStringLiteral("#89B4FA"));
        c.success = QColor(QStringLiteral("#34D399"));
        c.warning = QColor(QStringLiteral("#FBBF24"));
        c.danger = QColor(QStringLiteral("#F87171"));
        c.qrDark = QColor(QStringLiteral("#111827"));
        c.accentSoft = QColor(QStringLiteral("#17263F"));
        c.accentBorder = QColor(QStringLiteral("#2C4A7D"));
        c.successSoft = QColor(QStringLiteral("#123327"));
        c.successBorder = QColor(QStringLiteral("#1F6B50"));
        c.dangerSoft = QColor(QStringLiteral("#3A1E22"));
        c.dangerBorder = QColor(QStringLiteral("#6E3535"));
        c.warningSoft = QColor(QStringLiteral("#3A2C14"));
        c.warningBorder = QColor(QStringLiteral("#6E5322"));
        c.focusRing = QColor(QStringLiteral("#4C8DFF"));
        c.shadow = QColor(0, 0, 0, 70);
        c.windowShadow = QColor(0, 0, 0, 110);
    } else {
        c.background = QColor(QStringLiteral("#F3F5F9"));
        c.surface = QColor(QStringLiteral("#FFFFFF"));
        c.surfaceAlt = QColor(QStringLiteral("#F6F8FC"));
        c.surfaceHover = QColor(QStringLiteral("#EDF1F8"));
        c.border = QColor(QStringLiteral("#E1E6EF"));
        c.borderStrong = QColor(QStringLiteral("#CBD3E1"));
        c.text = QColor(QStringLiteral("#141A24"));
        c.muted = QColor(QStringLiteral("#566179"));
        c.accent = QColor(QStringLiteral("#2563EB"));
        c.accentHover = QColor(QStringLiteral("#1E55D3"));
        c.accentPress = QColor(QStringLiteral("#1946B3"));
        c.accentText = QColor(QStringLiteral("#FFFFFF"));
        c.brand = QColor(QStringLiteral("#4C8DFF"));
        c.success = QColor(QStringLiteral("#047857"));
        c.warning = QColor(QStringLiteral("#B45309"));
        c.danger = QColor(QStringLiteral("#C81E1E"));
        c.qrDark = QColor(QStringLiteral("#111827"));
        c.accentSoft = QColor(QStringLiteral("#EEF3FE"));
        c.accentBorder = QColor(QStringLiteral("#B7CCFA"));
        c.successSoft = QColor(QStringLiteral("#E0F2EC"));
        c.successBorder = QColor(QStringLiteral("#A7DCC9"));
        c.dangerSoft = QColor(QStringLiteral("#FBE6E6"));
        c.dangerBorder = QColor(QStringLiteral("#F3B5B5"));
        c.warningSoft = QColor(QStringLiteral("#FDF0DF"));
        c.warningBorder = QColor(QStringLiteral("#F2CF9B"));
        c.focusRing = QColor(QStringLiteral("#2563EB"));
        c.shadow = QColor(0x0B, 0x1B, 0x3A, 0x12);
        c.windowShadow = QColor(0x06, 0x12, 0x25, 0x33);
    }
    c.scrim = QColor(QStringLiteral("#00000073"));
    return c;
}

void loadFonts()
{
    if (g_fontsLoaded || !qApp) {
        return;
    }
    g_fontsLoaded = true;
    const auto add = [](const QString &path, QString &family) {
        const int id = QFontDatabase::addApplicationFont(path);
        if (id >= 0) {
            const QStringList families = QFontDatabase::applicationFontFamilies(id);
            if (!families.isEmpty()) {
                family = families.first();
            }
        }
    };
    QString inter;
    add(QStringLiteral(":/fonts/Inter-Regular.ttf"), inter);
    QString interMedium;
    add(QStringLiteral(":/fonts/Inter-Medium.ttf"), interMedium);
    QString interSemi;
    add(QStringLiteral(":/fonts/Inter-SemiBold.ttf"), interSemi);
    if (!inter.isEmpty()) g_uiFamily = inter;
    else if (!interMedium.isEmpty()) g_uiFamily = interMedium;
    else if (!interSemi.isEmpty()) g_uiFamily = interSemi;

    QString vazir;
    add(QStringLiteral(":/fonts/Vazirmatn.ttf"), vazir);
    if (!vazir.isEmpty()) g_arFamily = vazir;

    QString mono;
    add(QStringLiteral(":/fonts/SourceCodePro-Regular.otf"), mono);
    QString monoMedium;
    add(QStringLiteral(":/fonts/SourceCodePro-Medium.otf"), monoMedium);
    if (!mono.isEmpty()) g_monoFamily = mono;
    else if (!monoMedium.isEmpty()) g_monoFamily = monoMedium;
}

class GlyphEngine : public QIconEngine {
public:
    GlyphEngine(Theme::Glyph glyph, const QColor &color, bool fixed)
        : m_glyph(glyph)
        , m_color(color)
        , m_fixed(fixed)
    {
    }

    void paint(QPainter *painter, const QRect &rect, QIcon::Mode mode, QIcon::State) override
    {
        const Theme::Colors &c = Theme::colors();
        QColor color = m_color;
        if (!m_fixed) {
            if (mode == QIcon::Disabled) {
                color = c.muted;
            } else if (mode == QIcon::Active || mode == QIcon::Selected) {
                color = c.accent;
            } else {
                color = c.text;
            }
        }
        Theme::paintGlyph(painter, m_glyph, QRectF(rect), color);
    }

    QPixmap pixmap(const QSize &size, QIcon::Mode mode, QIcon::State state) override
    {
        return render(size, mode, state, 1.0);
    }

    QPixmap scaledPixmap(const QSize &size, QIcon::Mode mode, QIcon::State state,
                         qreal scale) override
    {
        return render(size, mode, state, scale);
    }

    QIconEngine *clone() const override { return new GlyphEngine(*this); }

private:
    QPixmap render(const QSize &size, QIcon::Mode mode, QIcon::State state, qreal scale)
    {
        const qreal ratio = scale > 0.0 ? scale : 1.0;
        QPixmap pixmap(QSize(qRound(size.width() * ratio), qRound(size.height() * ratio)));
        pixmap.setDevicePixelRatio(ratio);
        pixmap.fill(Qt::transparent);
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing, true);
        paint(&painter, QRect(QPoint(0, 0), size), mode, state);
        return pixmap;
    }

    Theme::Glyph m_glyph;
    QColor m_color;
    bool m_fixed;
};

QString buildStyleSheet(const Theme::Colors &c)
{
    QString css = QStringLiteral(R"qss(
QLabel { color: @text@; background: transparent; }
QLabel#Muted { color: @muted@; }
QLabel#Caption { color: @muted@; }
QLabel#Value { color: @text@; font-weight: 600; }
QLabel#CardTitle { color: @text@; font-weight: 600; }
QLineEdit { background: @surfaceAlt@; color: @text@; border: 1px solid @border@; border-radius: 12px; padding: 0px 12px; min-height: 34px; selection-background-color: @accent@; selection-color: @accentText@; }
QLineEdit:hover { border-color: @borderStrong@; }
QLineEdit:focus { border-color: @accent@; }
QComboBox QAbstractItemView { background: @surface@; color: @text@; border: 1px solid @border@; border-radius: 10px; padding: 4px; outline: none; selection-background-color: @accentSoft@; selection-color: @text@; }
QComboBox QAbstractItemView::item { padding: 6px 10px; border-radius: 6px; min-height: 22px; }
QScrollArea { border: none; background: transparent; }
QScrollArea > QWidget > QWidget { background: transparent; }
QAbstractScrollArea::corner { background: transparent; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: @borderStrong@; border-radius: 3px; min-height: 32px; }
QScrollBar::handle:vertical:hover { background: @muted@; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: @borderStrong@; border-radius: 3px; min-width: 32px; }
QScrollBar::handle:horizontal:hover { background: @muted@; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }
QMenu { background: @surface@; color: @text@; border: 1px solid @border@; border-radius: 12px; padding: 6px; }
QMenu::item { padding: 8px 30px 8px 14px; border-radius: 8px; min-height: 20px; }
QMenu::item:selected { background: @accentSoft@; color: @text@; }
QMenu::item:disabled { color: @muted@; }
QMenu::separator { height: 1px; background: @border@; margin: 6px 10px; }
QMenu::indicator { width: 14px; height: 14px; }
QToolTip { background: @surface@; color: @text@; border: 1px solid @border@; border-radius: 8px; padding: 6px 8px; }
QMessageBox { background: @surface@; }
QMessageBox QLabel { color: @text@; }
)qss");

    const auto replace = [&css](const char *key, const QString &value) {
        css.replace(QLatin1String(key), value);
    };
    replace("@surfaceAlt@", c.surfaceAlt.name());
    replace("@surface@", c.surface.name());
    replace("@borderStrong@", c.borderStrong.name());
    replace("@border@", c.border.name());
    replace("@text@", c.text.name());
    replace("@muted@", c.muted.name());
    replace("@accentSoft@", c.accentSoft.name());
    replace("@accentText@", c.accentText.name());
    replace("@accent@", c.accent.name());
    return css;
}

class ThemeWatcher : public QObject {
public:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::ThemeChange
            || event->type() == QEvent::ApplicationPaletteChange) {
            if (!g_applying) {
                QTimer::singleShot(0, []() { Theme::apply(); });
            }
        }
        return QObject::eventFilter(watched, event);
    }
};

}

namespace Theme {

void apply()
{
    if (g_applying) {
        return;
    }
    g_applying = true;
    QApplication::setApplicationName(QStringLiteral("orbiscreen-gui"));
    QApplication::setApplicationDisplayName(QStringLiteral("Orbiscreen"));
    QApplication::setDesktopFileName(QStringLiteral("com.orbiscreen.host"));

    const QColor systemWindow = QApplication::palette().color(QPalette::Window);
    if (QStyle *fusion = QStyleFactory::create(QStringLiteral("Fusion"))) {
        QApplication::setStyle(fusion);
    }

    loadFonts();
    g_colors = detectColors(systemWindow);
    g_ready = true;
    const Colors &c = g_colors;

    QPalette palette = QApplication::palette();
    palette.setColor(QPalette::Window, c.background);
    palette.setColor(QPalette::WindowText, c.text);
    palette.setColor(QPalette::Base, c.surface);
    palette.setColor(QPalette::AlternateBase, c.surfaceAlt);
    palette.setColor(QPalette::Text, c.text);
    palette.setColor(QPalette::Button, c.surfaceAlt);
    palette.setColor(QPalette::ButtonText, c.text);
    palette.setColor(QPalette::Highlight, c.accent);
    palette.setColor(QPalette::HighlightedText, c.accentText);
    palette.setColor(QPalette::PlaceholderText, c.muted);
    palette.setColor(QPalette::ToolTipBase, c.surface);
    palette.setColor(QPalette::ToolTipText, c.text);
    palette.setColor(QPalette::Light, c.surfaceHover);
    palette.setColor(QPalette::Midlight, c.surfaceHover);
    palette.setColor(QPalette::Mid, c.border);
    palette.setColor(QPalette::Dark, c.borderStrong);
    palette.setColor(QPalette::Shadow, c.background);
    palette.setColor(QPalette::Link, c.accent);
    palette.setColor(QPalette::Disabled, QPalette::Text, c.muted);
    palette.setColor(QPalette::Disabled, QPalette::WindowText, c.muted);
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, c.muted);
    palette.setColor(QPalette::Disabled, QPalette::Highlight, c.borderStrong);
    palette.setColor(QPalette::Disabled, QPalette::HighlightedText, c.muted);
    QApplication::setPalette(palette);
    QApplication::setFont(font(FontRole::Body));
    qApp->setStyleSheet(buildStyleSheet(c));
    QApplication::setWindowIcon(logoIcon());
    const QWidgetList allWidgets = QApplication::allWidgets();
    for (QWidget *widget : allWidgets) {
        if (!widget) continue;
        const QVariant role = widget->property("themeFont");
        if (role.isValid()) {
            bool ok = false;
            const int value = role.toInt(&ok);
            if (ok && value >= static_cast<int>(FontRole::Caption)
                && value <= static_cast<int>(FontRole::Tab)) {
                widget->setFont(font(static_cast<FontRole>(value)));
            }
        }
    }

    static ThemeWatcher *watcher = nullptr;
    if (!watcher) {
        watcher = new ThemeWatcher;
        qApp->installEventFilter(watcher);
    }
    const QWidgetList widgets = QApplication::topLevelWidgets();
    for (QWidget *widget : widgets) {
        if (widget) {
            widget->update();
        }
    }
    g_applying = false;
}

const Colors &colors()
{
    if (!g_ready) {
        g_colors = detectColors(QApplication::palette().color(QPalette::Window));
        g_ready = true;
    }
    return g_colors;
}

ToneColors tone(Tone value)
{
    const Colors &c = colors();
    switch (value) {
    case Tone::Accent:
        return {c.accent, c.accentSoft, c.accentBorder};
    case Tone::Success:
        return {c.success, c.successSoft, c.successBorder};
    case Tone::Warning:
        return {c.warning, c.warningSoft, c.warningBorder};
    case Tone::Danger:
        return {c.danger, c.dangerSoft, c.dangerBorder};
    case Tone::Muted:
        return {c.muted, c.surfaceAlt, c.border};
    case Tone::Neutral:
    default:
        return {c.text, c.surfaceAlt, c.border};
    }
}

int fontPixelSize(FontRole role)
{
    switch (role) {
    case FontRole::Caption:
        return 11;
    case FontRole::BodySmall:
        return 13;
    case FontRole::Body:
        return 14;
    case FontRole::Label:
        return 13;
    case FontRole::SectionTitle:
        return 15;
    case FontRole::Headline:
        return 22;
    case FontRole::AppTitle:
        return 22;
    case FontRole::PageHeader:
        return I18n::instance().lang() == Lang::Ar ? 26 : 28;
    case FontRole::Metric:
        return 13;
    case FontRole::Mono:
        return 12;
    case FontRole::Button:
        return 14;
    case FontRole::Tab:
        return 13;
    case FontRole::Prompt:
        return I18n::instance().lang() == Lang::Ar ? 13 : 15;
    }
    return 13;
}

QFont font(FontRole role)
{
    QFont result;
    const bool arabic = I18n::instance().lang() == Lang::Ar;
    QString family = arabic ? g_arFamily : g_uiFamily;
    int weight = QFont::Normal;
    switch (role) {
    case FontRole::Caption:
    case FontRole::Prompt:
        weight = QFont::Medium;
        break;
    case FontRole::BodySmall:
    case FontRole::Body:
        weight = QFont::Normal;
        break;
    case FontRole::Label:
    case FontRole::SectionTitle:
    case FontRole::Headline:
    case FontRole::AppTitle:
    case FontRole::PageHeader:
    case FontRole::Metric:
    case FontRole::Button:
    case FontRole::Tab:
        weight = QFont::DemiBold;
        break;
    case FontRole::Mono:
        family = g_monoFamily;
        weight = QFont::Normal;
        break;
    }
    result.setFamilies(QStringList{family, arabic ? g_uiFamily : g_arFamily, g_monoFamily});
    result.setPixelSize(fontPixelSize(role));
    result.setWeight(QFont::Weight(weight));
    return result;
}

QFont latinFont(int pixelSize, bool medium)
{
    QFont result;
    result.setFamilies(QStringList{g_uiFamily, g_monoFamily});
    result.setPixelSize(pixelSize);
    result.setWeight(medium ? QFont::DemiBold : QFont::Normal);
    return result;
}

QFont arabicFont(int pixelSize, bool medium)
{
    QFont result;
    result.setFamilies(QStringList{g_arFamily, g_uiFamily, g_monoFamily});
    result.setPixelSize(pixelSize);
    result.setWeight(medium ? QFont::DemiBold : QFont::Normal);
    return result;
}

QFont tabular(const QFont &base)
{
    QFont result = base;
#if QT_VERSION >= QT_VERSION_CHECK(6, 7, 0)
    result.setFeature(QFont::Tag("tnum"), 1);
#endif
    return result;
}

QFont mono(int pixelSize, bool medium)
{
    QFont result;
    result.setFamilies(QStringList{g_monoFamily, QStringLiteral("monospace")});
    result.setPixelSize(pixelSize);
    result.setWeight(medium ? QFont::Medium : QFont::Normal);
    return result;
}

QIcon glyph(Glyph value)
{
    return QIcon(new GlyphEngine(value, QColor(), false));
}

QIcon glyph(Glyph value, const QColor &color)
{
    return QIcon(new GlyphEngine(value, color, true));
}

QPixmap glyphPixmap(Glyph value, int size, const QColor &color, qreal dpr)
{
    const qreal ratio = dpr > 0.0 ? dpr : 1.0;
    QPixmap pixmap(QSize(qRound(size * ratio), qRound(size * ratio)));
    pixmap.setDevicePixelRatio(ratio);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    paintGlyph(&painter, value, QRectF(0, 0, size, size), color);
    return pixmap;
}

QPixmap mark(int size, qreal dpr)
{
    const qreal ratio = dpr > 0.0 ? dpr : 1.0;
    const QPixmap source(QStringLiteral(":/brand/orbiscreen-mark.png"));
    if (source.isNull()) {
        QPixmap empty(QSize(qRound(size * ratio), qRound(size * ratio)));
        empty.setDevicePixelRatio(ratio);
        empty.fill(Qt::transparent);
        return empty;
    }
    QPixmap result(QSize(qRound(size * ratio), qRound(size * ratio)));
    result.setDevicePixelRatio(ratio);
    result.fill(Qt::transparent);
    QPainter painter(&result);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.drawPixmap(QRectF(0, 0, size, size).toRect(),
                       source.scaled(QSize(qRound(size * ratio), qRound(size * ratio)),
                                     Qt::KeepAspectRatio, Qt::SmoothTransformation));
    return result;
}

QIcon logoIcon()
{
    QIcon icon;
    for (int size : {16, 24, 32, 48, 64, 128, 256}) {
        icon.addPixmap(mark(size));
    }
    return icon;
}

void paintGlyph(QPainter *painter, Glyph value, const QRectF &rect, const QColor &color)
{
    if (!painter) {
        return;
    }
    if (qMin(rect.width(), rect.height()) <= 0.0) {
        return;
    }
    DesignIcons::paint(painter, value, rect, color);
}

}
