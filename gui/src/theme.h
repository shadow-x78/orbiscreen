// Orbiscreen - Qt GUI theme helpers (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QColor>
#include <QFont>
#include <QIcon>
#include <QPixmap>
#include <QRectF>
#include <QString>

class QPainter;

namespace Theme {

enum class Glyph {
    Play,
    Stop,
    Restart,
    Refresh,
    Dashboard,
    Phone,
    Monitor,
    Doctor,
    Wifi,
    Usb,
    Copy,
    ExternalLink,
    Check,
    CheckMark,
    Warning,
    Error,
    Info,
    Download,
    More,
    Chevron,
    ChevronRight,
    ChevronLeft,
    Chip,
    Pen,
    Touch,
    Login,
    Layers,
    Minimize,
    Maximize,
    Restore,
    CloseWindow,
    Results,
    Guide,
    Mirror,
    MenuStop,
    MenuRestart,
    MenuRefresh,
    MenuDashboard,
    MenuUpdates,
    MenuAbout,
    MenuQuit,
    MenuCheck,
    Count,
};

struct Colors {
    bool dark = false;
    QColor background;
    QColor surface;
    QColor surfaceAlt;
    QColor surfaceHover;
    QColor border;
    QColor borderStrong;
    QColor text;
    QColor muted;
    QColor accent;
    QColor accentHover;
    QColor accentPress;
    QColor accentText;
    QColor brand;
    QColor success;
    QColor warning;
    QColor danger;
    QColor qrDark;
    QColor accentSoft;
    QColor accentBorder;
    QColor successSoft;
    QColor successBorder;
    QColor warningSoft;
    QColor warningBorder;
    QColor dangerSoft;
    QColor dangerBorder;
    QColor focusRing;
    QColor shadow;
    QColor windowShadow;
    QColor scrim;
};

enum class Tone {
    Accent,
    Success,
    Warning,
    Danger,
    Muted,
    Neutral,
};

struct ToneColors {
    QColor base;
    QColor soft;
    QColor border;
};

namespace Spacing {
constexpr int xs = 4;
constexpr int sm = 8;
constexpr int md = 12;
constexpr int lg = 16;
constexpr int xl = 20;
constexpr int xxl = 24;
constexpr int xxxl = 32;
}

namespace Radius {
constexpr int control = 12;
constexpr int tile = 14;
constexpr int card = 20;
constexpr int pill = 999;
constexpr int iconTile = 10;
constexpr int qr = 16;
constexpr int window = 20;
constexpr int nav = 14;
constexpr int small = 10;
}

namespace Metrics {
constexpr int windowWidth = 1040;
constexpr int windowHeight = 780;
constexpr int contentMaxWidth = 1040;
constexpr int pageGutter = 24;
constexpr int contentTop = 6;
constexpr int contentBottom = 8;
constexpr int cardGap = 12;
constexpr int gridGap = 16;
constexpr int headerHeight = 64;
constexpr int titleBarHeight = 32;
constexpr int navHeight = 62;
constexpr int navInset = 4;
constexpr int tabHeight = 34;
constexpr int controlHeight = 36;
constexpr int smallControlHeight = 36;
constexpr int iconButtonSize = 36;
constexpr int iconTileSize = 32;
constexpr int statusBarHeight = 32;
constexpr int qrTileSize = 152;
constexpr int badgeSize = 28;
constexpr int breakpointTwoColumns = 900;
constexpr int cardPadding = 20;
constexpr int shadowMargin = 32;
constexpr int headerLogoSize = 44;
constexpr int titleLogoSize = 18;
constexpr int tabIconSize = 18;
constexpr int buttonIconSize = 16;
constexpr int cardIconSize = 18;
}

enum class FontRole {
    Caption,
    BodySmall,
    Body,
    Label,
    SectionTitle,
    Headline,
    AppTitle,
    PageHeader,
    Metric,
    Mono,
    Button,
    Tab,
};

void apply();
const Colors &colors();
ToneColors tone(Tone value);
QColor statusColor(const QString &kind);

int fontPixelSize(FontRole role);
QFont font(FontRole role);
QFont latinFont(int pixelSize, bool medium = false);
QFont arabicFont(int pixelSize, bool medium = false);
QFont tabular(const QFont &base);
QFont mono(int pixelSize = 12, bool medium = false);
QIcon glyph(Glyph glyph);
QIcon glyph(Glyph glyph, const QColor &color);
QPixmap glyphPixmap(Glyph glyph, int size, const QColor &color, qreal dpr = 1.0);
QPixmap logo(int size, qreal dpr = 1.0);
QPixmap mark(int size, qreal dpr = 1.0);
QIcon logoIcon();

void paintGlyph(QPainter *painter, Glyph glyph, const QRectF &rect, const QColor &color);
void paintLogo(QPainter *painter, const QRectF &rect, const QColor &color,
               bool compact = false);

}
