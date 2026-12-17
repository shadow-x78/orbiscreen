#include "mainwindow.h"

#include "daemonclient.h"
#include "guiconfig.h"
#include "i18n.h"
#include "motion.h"
#include "moremenu.h"
#include "pages/connectpage.h"
#include "pages/displaypage.h"
#include "pages/doctorpage.h"
#include "theme.h"
#include "trayicon.h"
#include "uikit.h"

#include <QAbstractAnimation>
#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QCloseEvent>
#include <QEvent>
#include <QFontMetricsF>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QRandomGenerator>
#include <QResizeEvent>
#include <QScreen>
#include <QTimer>
#include <QUrl>
#include <QUrlQuery>
#include <QVBoxLayout>
#include <QWindow>
#include <functional>

static QString t(const char *key)
{
    return I18n::instance().t(QString::fromLatin1(key));
}

static QString escaped(const QString &text)
{
    QString result = text;
    result.replace(QLatin1Char('&'), QStringLiteral("&&"));
    return result;
}

class WindowSurface : public QWidget {
public:
    explicit WindowSurface(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("WindowSurface"));
        setMouseTracking(true);
        m_layout = new QVBoxLayout(this);
        m_layout->setSpacing(0);
        setMargins(Theme::Metrics::shadowMargin);
    }

    QVBoxLayout *contentLayout() const { return m_layout; }

    void setMaximizedState(bool maximized)
    {
        m_maximized = maximized;
        updateMargins();
        update();
    }

    void setNativeFrame(bool native)
    {
        m_nativeFrame = native;
        updateMargins();
        update();
    }

    int shadowMargin() const
    {
        return (m_maximized || m_nativeFrame) ? 0 : Theme::Metrics::shadowMargin;
    }

    QRectF surfaceRect() const
    {
        const qreal margin = shadowMargin();
        return QRectF(rect()).adjusted(margin, margin, -margin, -margin);
    }

protected:
    void updateMargins()
    {
        const int margin = shadowMargin();
        m_layout->setContentsMargins(margin, margin, margin, margin);
    }

    void setMargins(int margin)
    {
        m_layout->setContentsMargins(margin, margin, margin, margin);
    }

    Qt::Edges edgesAt(const QPointF &position) const
    {
        if (m_maximized || m_nativeFrame) return Qt::Edges();
        const QRectF surface = surfaceRect();
        const qreal threshold = 6.0;
        const bool left = position.x() < surface.left() + threshold;
        const bool right = position.x() > surface.right() - threshold;
        const bool top = position.y() < surface.top() + threshold;
        const bool bottom = position.y() > surface.bottom() - threshold;
        Qt::Edges edges;
        if (left) edges |= Qt::LeftEdge;
        if (right) edges |= Qt::RightEdge;
        if (top) edges |= Qt::TopEdge;
        if (bottom) edges |= Qt::BottomEdge;
        return edges;
    }

    static Qt::CursorShape cursorForEdges(Qt::Edges edges)
    {
        const bool left = edges.testFlag(Qt::LeftEdge);
        const bool right = edges.testFlag(Qt::RightEdge);
        const bool top = edges.testFlag(Qt::TopEdge);
        const bool bottom = edges.testFlag(Qt::BottomEdge);
        if ((left && top) || (right && bottom)) return Qt::SizeFDiagCursor;
        if ((right && top) || (left && bottom)) return Qt::SizeBDiagCursor;
        if (left || right) return Qt::SizeHorCursor;
        if (top || bottom) return Qt::SizeVerCursor;
        return Qt::ArrowCursor;
    }

    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        const Theme::Colors &c = Theme::colors();
        const QRectF surface = surfaceRect();
        if (m_nativeFrame) {
            painter.fillRect(rect(), c.background);
            return;
        }
        const qreal radius = m_maximized ? 0.0 : Theme::Radius::window;
        if (!m_maximized) {
            for (int i = 12; i >= 1; --i) {
                QColor shadow = c.windowShadow;
                const qreal factor = qreal(i) / 12.0;
                shadow.setAlphaF(qBound<qreal>(0.0, c.windowShadow.alphaF() * 0.08 * (1.0 - factor * 0.6), 1.0));
                QPainterPath layer;
                layer.addRoundedRect(surface.adjusted(-i, -i * 0.55 + i * 0.35,
                                                      i, i * 0.55 + i * 0.35),
                                     radius + i * 0.6, radius + i * 0.6);
                painter.fillPath(layer, shadow);
            }
        }
        QPainterPath path;
        path.addRoundedRect(surface.adjusted(0.5, 0.5, -0.5, -0.5), radius, radius);
        painter.fillPath(path, c.background);
        painter.setPen(QPen(c.borderStrong, 1.0));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(path);
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (m_manualResize) {
            const QPoint delta = event->globalPosition().toPoint() - m_pressGlobal;
            QRect geometry = m_startGeometry;
            if (m_resizeEdges.testFlag(Qt::LeftEdge)) geometry.setLeft(geometry.left() + delta.x());
            if (m_resizeEdges.testFlag(Qt::RightEdge)) geometry.setRight(geometry.right() + delta.x());
            if (m_resizeEdges.testFlag(Qt::TopEdge)) geometry.setTop(geometry.top() + delta.y());
            if (m_resizeEdges.testFlag(Qt::BottomEdge)) geometry.setBottom(geometry.bottom() + delta.y());
            if (geometry.width() >= minimumWidth() && geometry.height() >= minimumHeight()) {
                window()->setGeometry(geometry);
            }
            return;
        }
        setCursor(cursorForEdges(edgesAt(event->position())));
        QWidget::mouseMoveEvent(event);
    }

    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton) {
            const Qt::Edges edges = edgesAt(event->position());
            if (edges != Qt::Edges()) {
                if (window() && window()->windowHandle()
                    && window()->windowHandle()->startSystemResize(edges)) {
                    event->accept();
                    return;
                }
                m_manualResize = true;
                m_resizeEdges = edges;
                m_pressGlobal = event->globalPosition().toPoint();
                m_startGeometry = window()->geometry();
                event->accept();
                return;
            }
        }
        QWidget::mousePressEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override
    {
        m_manualResize = false;
        QWidget::mouseReleaseEvent(event);
    }

    void leaveEvent(QEvent *event) override
    {
        if (!m_manualResize) unsetCursor();
        QWidget::leaveEvent(event);
    }

private:
    QVBoxLayout *m_layout = nullptr;
    bool m_maximized = false;
    bool m_nativeFrame = false;
    bool m_manualResize = false;
    Qt::Edges m_resizeEdges;
    QPoint m_pressGlobal;
    QRect m_startGeometry;
};

class TitleButton : public QAbstractButton {
public:
    explicit TitleButton(Theme::Glyph glyph, bool danger = false, QWidget *parent = nullptr)
        : QAbstractButton(parent)
        , m_glyph(glyph)
        , m_danger(danger)
    {
        setFixedSize(24, 24);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
    }

    void setGlyph(Theme::Glyph glyph)
    {
        m_glyph = glyph;
        update();
    }

protected:
    void enterEvent(QEnterEvent *event) override
    {
        QAbstractButton::enterEvent(event);
        update();
    }

    void leaveEvent(QEvent *event) override
    {
        QAbstractButton::leaveEvent(event);
        update();
    }

    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        const Theme::Colors &c = Theme::colors();
        const bool active = underMouse() || isDown();
        if (active) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(m_danger ? c.dangerSoft : c.surfaceHover);
            painter.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 7.0, 7.0);
        }
        const QColor color = !isEnabled() ? c.muted
            : (m_danger && active ? c.danger : (active ? c.text : c.muted));
        Theme::paintGlyph(&painter, m_glyph, QRectF(4, 4, 16, 16), color);
        if (hasFocus()) {
            painter.setPen(QPen(c.focusRing, 1.2));
            painter.setBrush(Qt::NoBrush);
            painter.drawRoundedRect(QRectF(rect()).adjusted(1.0, 1.0, -1.0, -1.0), 6.0, 6.0);
        }
    }

private:
    Theme::Glyph m_glyph;
    bool m_danger = false;
};

class TitleBar : public QWidget {
public:
    explicit TitleBar(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("TitleBar"));
        setLayoutDirection(Qt::LeftToRight);
        setFixedHeight(Theme::Metrics::titleBarHeight);
        m_layout = new QHBoxLayout(this);
        m_layout->setContentsMargins(8, 4, 8, 4);
        m_logo = new UiKit::LogoWidget(Theme::Metrics::titleLogoSize, this);
        m_title = new QLabel(QStringLiteral("Orbiscreen"), this);
        QFont titleFont = Theme::font(Theme::FontRole::Caption);
        titleFont.setWeight(QFont::DemiBold);
        m_title->setFont(titleFont);
        m_minimize = new TitleButton(Theme::Glyph::Minimize, false, this);
        m_minimize->setObjectName(QStringLiteral("TitleMinimize"));
        m_maximize = new TitleButton(Theme::Glyph::Maximize, false, this);
        m_maximize->setObjectName(QStringLiteral("TitleMaximize"));
        m_close = new TitleButton(Theme::Glyph::CloseWindow, true, this);
        m_close->setObjectName(QStringLiteral("TitleClose"));
        connect(m_minimize, &QAbstractButton::clicked, this, [this]() {
            if (m_onMinimize) m_onMinimize();
        });
        connect(m_maximize, &QAbstractButton::clicked, this, [this]() {
            if (m_onToggleMaximize) m_onToggleMaximize();
        });
        connect(m_close, &QAbstractButton::clicked, this, [this]() {
            if (m_onClose) m_onClose();
        });
        rebuildLayout();
    }

    void setControlsOnLeft(bool onLeft)
    {
        if (m_controlsOnLeft == onLeft) return;
        m_controlsOnLeft = onLeft;
        rebuildLayout();
        update();
    }

    void rebuildLayout()
    {
        while (QLayoutItem *item = m_layout->takeAt(0)) {
            delete item;
        }
        m_layout->setDirection(QBoxLayout::LeftToRight);
        m_layout->setSpacing(0);
        const auto add = [this](QWidget *widget, Qt::Alignment alignment = Qt::Alignment()) {
            m_layout->addWidget(widget, 0, alignment);
        };
        const bool rtl = QApplication::layoutDirection() == Qt::RightToLeft;
        const bool left = m_controlsOnLeft || rtl;
        if (left) {
            add(m_minimize, Qt::AlignVCenter);
            m_layout->addSpacing(6);
            add(m_maximize, Qt::AlignVCenter);
            m_layout->addSpacing(6);
            add(m_close, Qt::AlignVCenter);
            if (rtl) {
                m_layout->addStretch(1);
                add(m_title, Qt::AlignVCenter);
                m_layout->addSpacing(6);
                add(m_logo, Qt::AlignVCenter);
            } else {
                m_layout->addSpacing(12);
                add(m_logo, Qt::AlignVCenter);
                m_layout->addSpacing(6);
                add(m_title, Qt::AlignVCenter);
                m_layout->addStretch(1);
            }
        } else {
            add(m_logo, Qt::AlignVCenter);
            m_layout->addSpacing(6);
            add(m_title, Qt::AlignVCenter);
            m_layout->addStretch(1);
            add(m_minimize, Qt::AlignVCenter);
            m_layout->addSpacing(6);
            add(m_maximize, Qt::AlignVCenter);
            m_layout->addSpacing(6);
            add(m_close, Qt::AlignVCenter);
        }
    }

    void setCallbacks(std::function<void()> minimize, std::function<void()> toggleMaximize,
                      std::function<void()> close)
    {
        m_onMinimize = std::move(minimize);
        m_onToggleMaximize = std::move(toggleMaximize);
        m_onClose = std::move(close);
    }

    void setMaximized(bool maximized)
    {
        m_maximized = maximized;
        m_maximize->setGlyph(maximized ? Theme::Glyph::Restore : Theme::Glyph::Maximize);
        retranslate();
        update();
    }

    void retranslate()
    {
        rebuildLayout();
        m_minimize->setToolTip(t("windowMinimize"));
        m_minimize->setAccessibleName(t("windowMinimize"));
        m_maximize->setToolTip(m_maximized ? t("windowRestore") : t("windowMaximize"));
        m_maximize->setAccessibleName(m_maximized ? t("windowRestore") : t("windowMaximize"));
        m_close->setToolTip(t("windowClose"));
        m_close->setAccessibleName(t("windowClose"));
    }

protected:
    void changeEvent(QEvent *event) override
    {
        QWidget::changeEvent(event);
        if (event->type() == QEvent::LayoutDirectionChange) {
            rebuildLayout();
        }
    }

    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        const Theme::Colors &c = Theme::colors();
        const qreal radius = m_maximized ? 0.0 : Theme::Radius::window;
        QPainterPath path;
        const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, 0);
        path.moveTo(r.left(), r.bottom());
        path.lineTo(r.left(), r.top() + radius);
        path.quadTo(r.left(), r.top(), r.left() + radius, r.top());
        path.lineTo(r.right() - radius, r.top());
        path.quadTo(r.right(), r.top(), r.right(), r.top() + radius);
        path.lineTo(r.right(), r.bottom());
        path.closeSubpath();
        painter.fillPath(path, c.surface);
        painter.setPen(QPen(c.border, 1.0));
        painter.drawLine(QPointF(0.5, height() - 0.5), QPointF(width() - 0.5, height() - 0.5));
    }

    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton) {
            if (window() && window()->windowHandle()
                && window()->windowHandle()->startSystemMove()) {
                event->accept();
                return;
            }
            m_dragging = true;
            m_dragOffset = event->globalPosition().toPoint()
                - window()->frameGeometry().topLeft();
            event->accept();
            return;
        }
        QWidget::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent *event) override
    {
        if (m_dragging) {
            window()->move(event->globalPosition().toPoint() - m_dragOffset);
            event->accept();
            return;
        }
        QWidget::mouseMoveEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override
    {
        m_dragging = false;
        QWidget::mouseReleaseEvent(event);
    }

    void mouseDoubleClickEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton && m_onToggleMaximize) {
            m_onToggleMaximize();
            event->accept();
            return;
        }
        QWidget::mouseDoubleClickEvent(event);
    }

private:
    QHBoxLayout *m_layout = nullptr;
    UiKit::LogoWidget *m_logo = nullptr;
    QLabel *m_title = nullptr;
    TitleButton *m_minimize = nullptr;
    TitleButton *m_maximize = nullptr;
    TitleButton *m_close = nullptr;
    bool m_controlsOnLeft = false;
    std::function<void()> m_onMinimize;
    std::function<void()> m_onToggleMaximize;
    std::function<void()> m_onClose;
    bool m_maximized = false;
    bool m_dragging = false;
    QPoint m_dragOffset;
};

class HeaderBar : public QWidget {
public:
    explicit HeaderBar(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setFixedHeight(Theme::Metrics::headerHeight);
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        const Theme::Colors &c = Theme::colors();
        painter.fillRect(QRectF(1, 0, width() - 2, height()), c.surface);
        painter.setPen(QPen(c.border, 1.0));
        painter.drawLine(QPointF(1, height() - 0.5), QPointF(width() - 1, height() - 0.5));
    }
};

class StatusBarWidget : public QWidget {
public:
    explicit StatusBarWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setFixedHeight(Theme::Metrics::statusBarHeight);
        auto *layout = new QHBoxLayout(this);
        layout->setContentsMargins(24, 0, 24, 0);
        layout->setSpacing(0);
        m_resolution = new QLabel(this);
        m_ports = new QLabel(this);
        m_devices = new QLabel(this);
        const QFont mono = Theme::mono(11);
        for (QLabel *label : {m_resolution, m_ports, m_devices}) {
            label->setFont(mono);
            label->setObjectName(QStringLiteral("Muted"));
            label->setTextFormat(Qt::PlainText);
            layout->addWidget(label, 1, Qt::AlignVCenter);
        }
    }

    QLabel *resolutionLabel() const { return m_resolution; }
    QLabel *portsLabel() const { return m_ports; }
    QLabel *devicesLabel() const { return m_devices; }

    void setRounded(bool rounded)
    {
        m_rounded = rounded;
        update();
    }

    void setTextDirection(bool rtl)
    {
        m_resolution->setAlignment((rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter);
        m_ports->setAlignment(Qt::AlignCenter);
        m_devices->setAlignment((rtl ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter);
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        const Theme::Colors &c = Theme::colors();
        const qreal radius = m_rounded ? Theme::Radius::window : 0.0;
        QPainterPath path;
        path.moveTo(0.5, 0);
        path.lineTo(width() - 0.5, 0);
        path.lineTo(width() - 0.5, height() - radius - 0.5);
        if (radius > 0) path.quadTo(width() - 0.5, height() - 0.5,
                                    width() - radius - 0.5, height() - 0.5);
        path.lineTo(radius + 0.5, height() - 0.5);
        if (radius > 0) path.quadTo(0.5, height() - 0.5, 0.5, height() - radius - 0.5);
        path.closeSubpath();
        painter.fillPath(path, c.surface);
        painter.setPen(QPen(c.border, 1.0));
        painter.drawLine(QPointF(1, 0.5), QPointF(width() - 1, 0.5));
        painter.drawPath(path);
    }

private:
    QLabel *m_resolution = nullptr;
    QLabel *m_ports = nullptr;
    QLabel *m_devices = nullptr;
    bool m_rounded = true;
};

class UpdateBarWidget : public QFrame {
public:
    explicit UpdateBarWidget(QWidget *parent = nullptr)
        : QFrame(parent)
    {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setMaximumHeight(0);
        hide();
        m_effect = new QGraphicsOpacityEffect(this);
        m_effect->setOpacity(0.0);
        setGraphicsEffect(m_effect);
        auto *layout = new QHBoxLayout(this);
        layout->setContentsMargins(14, 8, 14, 8);
        layout->setSpacing(12);
        layout->addWidget(new UiKit::IconTile(Theme::Glyph::Download, Theme::Tone::Accent, 32,
                                              this), 0, Qt::AlignVCenter);
        m_text = UiKit::label(QString(), QString(), true);
        m_text->setFont(Theme::font(Theme::FontRole::Body));
        layout->addWidget(m_text, 1, Qt::AlignVCenter);
        m_download = UiKit::button(t("download"), QStringLiteral("primary"));
        m_download->setSmall(true);
        m_later = UiKit::button(t("later"), QStringLiteral("ghost"));
        m_later->setSmall(true);
        layout->addWidget(m_download, 0, Qt::AlignVCenter);
        layout->addWidget(m_later, 0, Qt::AlignVCenter);
        m_maxAnim = new QPropertyAnimation(this, "maximumHeight", this);
        m_opacityAnim = new QPropertyAnimation(m_effect, "opacity", this);
        connect(m_maxAnim, &QPropertyAnimation::finished, this, [this]() {
            if (!m_shown) hide();
        });
    }

    UiKit::OrbiButton *downloadButton() const { return m_download; }
    UiKit::OrbiButton *laterButton() const { return m_later; }

    void setText(const QString &text)
    {
        m_text->setText(text);
        updateGeometry();
    }

    void setShown(bool shown)
    {
        if (m_shown == shown) return;
        m_shown = shown;
        m_maxAnim->stop();
        m_opacityAnim->stop();
        if (!Motion::enabled()) {
            setMaximumHeight(shown ? preferredHeight() : 0);
            m_effect->setOpacity(shown ? 1.0 : 0.0);
            setVisible(shown);
            return;
        }
        const int targetHeight = shown ? preferredHeight() : 0;
        if (shown) show();
        m_maxAnim->setDuration(Motion::page());
        m_maxAnim->setStartValue(maximumHeight());
        m_maxAnim->setEndValue(targetHeight);
        m_maxAnim->setEasingCurve(Motion::outCubic());
        m_opacityAnim->setDuration(Motion::normal());
        m_opacityAnim->setStartValue(m_effect->opacity());
        m_opacityAnim->setEndValue(shown ? 1.0 : 0.0);
        m_opacityAnim->setEasingCurve(Motion::outCubic());
        m_maxAnim->start();
        m_opacityAnim->start();
    }

    int preferredHeight() const
    {
        return qMax(48, sizeHint().height());
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        const Theme::Colors &c = Theme::colors();
        QPainterPath path;
        path.addRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 14.0, 14.0);
        painter.fillPath(path, c.surface);
        painter.setPen(QPen(c.border, 1.0));
        painter.setBrush(Qt::NoBrush);
        painter.drawPath(path);
    }

private:
    QLabel *m_text = nullptr;
    UiKit::OrbiButton *m_download = nullptr;
    UiKit::OrbiButton *m_later = nullptr;
    QGraphicsOpacityEffect *m_effect = nullptr;
    QPropertyAnimation *m_maxAnim = nullptr;
    QPropertyAnimation *m_opacityAnim = nullptr;
    bool m_shown = false;
};

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    buildUi();
}

void MainWindow::buildUi()
{
    m_useSystemFrame = GuiConfig::optionalBool(QStringLiteral("use_system_window_frame"))
                           .value_or(GuiConfig::systemUsesTiling());
    m_controlsOnLeft = GuiConfig::optionalBool(QStringLiteral("window_controls_on_left"))
                           .value_or(GuiConfig::systemWindowControlsOnLeft());
    setWindowTitle(QStringLiteral("Orbiscreen"));
    setWindowFlags(m_useSystemFrame ? Qt::Window
                                    : (Qt::Window | Qt::FramelessWindowHint));
    setAttribute(Qt::WA_TranslucentBackground, !m_useSystemFrame);
    const int margin = m_useSystemFrame ? 0 : Theme::Metrics::shadowMargin;
    setMinimumSize(800 + margin * 2, 600 + margin * 2);
    resize(Theme::Metrics::windowWidth + margin * 2,
           Theme::Metrics::windowHeight + margin * 2);

    m_client = new DaemonClient(this);
    m_tray = new TrayIcon(this);
    m_connect = new ConnectPage;
    m_display = new DisplayPage;
    m_doctor = new DoctorPage;

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);
    m_surface = new WindowSurface(this);
    m_surface->setNativeFrame(m_useSystemFrame);
    outer->addWidget(m_surface);
    QVBoxLayout *surfaceLayout = m_surface->contentLayout();
    surfaceLayout->setSpacing(0);

    m_titleBar = new TitleBar(m_surface);
    m_titleBar->setControlsOnLeft(m_controlsOnLeft);
    m_titleBar->setVisible(!m_useSystemFrame);
    m_titleBar->setCallbacks(
        [this]() { showMinimized(); },
        [this]() { if (isMaximized()) showNormal(); else showMaximized(); },
        [this]() { close(); });
    surfaceLayout->addWidget(m_titleBar);

    m_headerBar = new HeaderBar(m_surface);
    auto *headerLayout = new QHBoxLayout(m_headerBar);
    headerLayout->setContentsMargins(24, 10, 24, 10);
    headerLayout->setSpacing(10);
    m_appIcon = new UiKit::LogoWidget(Theme::Metrics::headerLogoSize, m_headerBar);
    headerLayout->addWidget(m_appIcon, 0, Qt::AlignVCenter);
    auto *titleBox = new QVBoxLayout;
    titleBox->setContentsMargins(0, 0, 0, 0);
    titleBox->setSpacing(0);
    m_appTitle = new QLabel(QStringLiteral("Orbiscreen"), m_headerBar);
    m_appTitle->setProperty("themeFont", int(Theme::FontRole::AppTitle));
    m_appTitle->setFont(Theme::font(Theme::FontRole::AppTitle));
    m_appTagline = UiKit::label(t("appTagline"), QStringLiteral("Small"), false);
    titleBox->addWidget(m_appTitle);
    titleBox->addWidget(m_appTagline);
    headerLayout->addLayout(titleBox);
    headerLayout->addStretch(1);
    m_statusPill = new UiKit::StatusPill(m_headerBar);
    headerLayout->addWidget(m_statusPill, 0, Qt::AlignVCenter);
    m_headerAction = new UiKit::OrbiButton(QString(), Theme::Glyph::Play,
                                           QStringLiteral("primary"));
    headerLayout->addWidget(m_headerAction, 0, Qt::AlignVCenter);
    m_menuButton = UiKit::iconButton(Theme::Glyph::More, t("moreOptions"));
    m_menuButton->setObjectName(QStringLiteral("MoreButton"));
    headerLayout->addWidget(m_menuButton, 0, Qt::AlignVCenter);
    surfaceLayout->addWidget(m_headerBar);

    auto *navRow = new QWidget(m_surface);
    navRow->setFixedHeight(Theme::Metrics::navHeight);
    auto *navLayout = new QHBoxLayout(navRow);
    navLayout->setContentsMargins(24, 10, 24, 10);
    navLayout->setSpacing(0);
    m_nav = new UiKit::NavTabs(navRow);
    m_nav->addTab(t("tabConnect"), Theme::Glyph::Phone);
    m_nav->addTab(t("tabDisplay"), Theme::Glyph::Monitor);
    m_nav->addTab(t("tabDoctor"), Theme::Glyph::Doctor);
    navLayout->addWidget(m_nav, 0, Qt::AlignVCenter);
    navLayout->addStretch(1);
    surfaceLayout->addWidget(navRow);

    m_updateWrap = new QWidget(m_surface);
    auto *updateLayout = new QHBoxLayout(m_updateWrap);
    updateLayout->setContentsMargins(24, 0, 24, 0);
    updateLayout->setSpacing(0);
    m_updateBar = new UpdateBarWidget(m_updateWrap);
    updateLayout->addWidget(m_updateBar);
    surfaceLayout->addWidget(m_updateWrap);

    m_stack = new UiKit::PageStack(m_surface);
    m_stack->addPage(m_connect);
    m_stack->addPage(m_display);
    m_stack->addPage(m_doctor);
    m_stack->setCurrentIndex(0);
    surfaceLayout->addWidget(m_stack, 1);

    m_statusBar = new StatusBarWidget(m_surface);
    m_statusBar->setRounded(!m_useSystemFrame);
    surfaceLayout->addWidget(m_statusBar);
    createStatusBar();

    m_toast = new UiKit::ToastHost(this);
    m_aboutDialog = new UiKit::AboutDialog(this);

    createActions();
    createMoreMenu();

    connect(m_updateBar->downloadButton(), &QAbstractButton::clicked, this,
            [this]() { openUrl(m_updateUrl); });
    connect(m_updateBar->laterButton(), &QAbstractButton::clicked, this,
            [this]() { m_updateBar->setShown(false); });
    connect(m_headerAction, &QAbstractButton::clicked, this, &MainWindow::toggleService);
    connect(m_menuButton, &QAbstractButton::clicked, this, &MainWindow::openMoreMenu);

    connectSignals();

    m_autostart = DaemonClient::isAutostartEnabled();
    m_display->setAutostart(m_autostart);

    QString desktop = qEnvironmentVariable("XDG_CURRENT_DESKTOP");
    if (desktop.contains(QStringLiteral("KDE"), Qt::CaseInsensitive)) {
        desktop = QStringLiteral("KDE Plasma");
    } else if (desktop.contains(QStringLiteral("GNOME"), Qt::CaseInsensitive)) {
        desktop = QStringLiteral("GNOME");
    }
    if (!desktop.isEmpty()) {
        m_display->setDesktopName(desktop);
        m_connect->setDesktopName(desktop);
    }

    retranslate();
    applyState();
    m_client->refreshStatus();
    QTimer::singleShot(2500, this, &MainWindow::checkForUpdates);

    if (QScreen *screen = QApplication::primaryScreen()) {
        const QRect available = screen->availableGeometry();
        move(available.center() - rect().center());
    }
}

void MainWindow::createStatusBar()
{
    m_resolutionLabel = m_statusBar->resolutionLabel();
    m_portsLabel = m_statusBar->portsLabel();
    m_clientsLabel = m_statusBar->devicesLabel();
}

void MainWindow::createActions()
{
    m_startStop = new QAction(this);
    connect(m_startStop, &QAction::triggered, this, &MainWindow::toggleService);

    m_restart = new QAction(this);
    connect(m_restart, &QAction::triggered, this, &MainWindow::restartService);

    m_refresh = new QAction(this);
    m_refresh->setShortcut(QKeySequence::Refresh);
    connect(m_refresh, &QAction::triggered, this, [this]() { m_client->refreshStatus(); });
    addAction(m_refresh);

    m_quit = new QAction(this);
    m_quit->setShortcut(QKeySequence::Quit);
    connect(m_quit, &QAction::triggered, this, &MainWindow::quitApplication);
    addAction(m_quit);

    m_about = new QAction(this);
    connect(m_about, &QAction::triggered, this, &MainWindow::showAbout);

    m_checkUpdates = new QAction(this);
    connect(m_checkUpdates, &QAction::triggered, this, &MainWindow::checkForUpdates);

    m_viewConnect = new QAction(this);
    connect(m_viewConnect, &QAction::triggered, this, [this]() { m_nav->setCurrentIndex(0); });
    m_viewDisplay = new QAction(this);
    connect(m_viewDisplay, &QAction::triggered, this, [this]() { m_nav->setCurrentIndex(1); });
    m_viewDoctor = new QAction(this);
    connect(m_viewDoctor, &QAction::triggered, this, [this]() { m_nav->setCurrentIndex(2); });

    m_openDashboard = new QAction(this);
    m_openDashboard->setShortcut(QKeySequence(QStringLiteral("Ctrl+D")));
    connect(m_openDashboard, &QAction::triggered, this, [this]() { openUrl(m_url); });
    addAction(m_openDashboard);

    m_langEn = new QAction(QStringLiteral("English"), this);
    m_langEn->setCheckable(true);
    m_langAr = new QAction(QStringLiteral("العربية"), this);
    m_langAr->setCheckable(true);
    auto *languages = new QActionGroup(this);
    languages->setExclusive(true);
    languages->addAction(m_langEn);
    languages->addAction(m_langAr);
    connect(m_langEn, &QAction::triggered, this, [this]() { setLanguage(Lang::En); });
    connect(m_langAr, &QAction::triggered, this, [this]() { setLanguage(Lang::Ar); });
}

void MainWindow::createMoreMenu()
{
    m_moreMenu = new MoreMenuOverlay(this);
    m_moreMenu->hide();
}

void MainWindow::openMoreMenu()
{
    if (!m_moreMenu) return;
    m_moreMenu->setGeometry(rect());
    m_moreMenu->openMenu(buildMoreMenuItems(), m_menuButton);
}

QList<MoreMenuItem> MainWindow::buildMoreMenuItems()
{
    QList<MoreMenuItem> items;
    auto addAction = [&items](const QString &text, Theme::Glyph glyph,
                              const QString &shortcut, std::function<void()> fn) {
        MoreMenuItem item;
        item.kind = MoreMenuItem::Kind::Action;
        item.text = text;
        item.glyph = glyph;
        item.shortcut = shortcut;
        item.onActivate = std::move(fn);
        items.append(item);
    };
    auto addSeparator = [&items]() {
        MoreMenuItem item;
        item.kind = MoreMenuItem::Kind::Separator;
        items.append(item);
    };

    addAction(m_startStop->text(),
              m_status.report.running ? Theme::Glyph::Stop : Theme::Glyph::Play,
              QString(),
              [this]() { m_startStop->trigger(); });
    addAction(m_restart->text(), Theme::Glyph::Restart, QString(),
              [this]() { m_restart->trigger(); });
    addAction(m_refresh->text(), Theme::Glyph::Refresh, QStringLiteral("F5"),
              [this]() { m_refresh->trigger(); });
    addAction(m_openDashboard->text(), Theme::Glyph::Dashboard, QStringLiteral("Ctrl+D"),
              [this]() { m_openDashboard->trigger(); });
    addSeparator();

    MoreMenuItem viewMenu;
    viewMenu.kind = MoreMenuItem::Kind::Submenu;
    viewMenu.text = t("menuView");
    for (QAction *action : {m_viewConnect, m_viewDisplay, m_viewDoctor}) {
        MoreMenuItem child;
        child.kind = MoreMenuItem::Kind::Action;
        child.text = action->text();
        QAction *target = action;
        child.onActivate = [target]() { target->trigger(); };
        viewMenu.children.append(child);
    }
    items.append(viewMenu);

    MoreMenuItem windowMenu;
    windowMenu.kind = MoreMenuItem::Kind::Submenu;
    windowMenu.text = t("menuWindow");
    MoreMenuItem systemFrame;
    systemFrame.kind = MoreMenuItem::Kind::Checkbox;
    systemFrame.text = t("windowUseSystemFrame");
    systemFrame.checked = m_useSystemFrame;
    systemFrame.onActivate = [this]() { setUseSystemFrame(!m_useSystemFrame); };
    windowMenu.children.append(systemFrame);
    MoreMenuItem controlsLeft;
    controlsLeft.kind = MoreMenuItem::Kind::Checkbox;
    controlsLeft.text = t("windowControlsOnLeft");
    controlsLeft.checked = m_controlsOnLeft;
    controlsLeft.keepOpen = true;
    controlsLeft.onActivate = [this]() {
        setControlsOnLeft(!m_controlsOnLeft);
        if (m_moreMenu && m_moreMenu->isOpen()) {
            m_moreMenu->rebuild(buildMoreMenuItems());
        }
    };
    windowMenu.children.append(controlsLeft);
    items.append(windowMenu);

    MoreMenuItem languageMenu;
    languageMenu.kind = MoreMenuItem::Kind::Submenu;
    languageMenu.text = t("menuLanguage");
    MoreMenuItem english;
    english.kind = MoreMenuItem::Kind::Checkbox;
    english.text = QStringLiteral("English");
    english.checked = I18n::instance().lang() == Lang::En;
    english.onActivate = [this]() { setLanguage(Lang::En); };
    languageMenu.children.append(english);
    MoreMenuItem arabic;
    arabic.kind = MoreMenuItem::Kind::Checkbox;
    arabic.text = QStringLiteral("العربية");
    arabic.checked = I18n::instance().lang() == Lang::Ar;
    arabic.onActivate = [this]() { setLanguage(Lang::Ar); };
    languageMenu.children.append(arabic);
    items.append(languageMenu);
    addSeparator();

    addAction(m_checkUpdates->text(), Theme::Glyph::Download, QString(),
              [this]() { m_checkUpdates->trigger(); });
    addAction(m_about->text(), Theme::Glyph::Info, QString(),
              [this]() { m_about->trigger(); });
    addSeparator();
    addAction(m_quit->text(), Theme::Glyph::CloseWindow, QStringLiteral("Ctrl+Q"),
              [this]() { m_quit->trigger(); });
    return items;
}

void MainWindow::setUseSystemFrame(bool enabled)
{
    if (m_useSystemFrame == enabled) return;
    GuiConfig::setBool(QStringLiteral("use_system_window_frame"), enabled);
    m_useSystemFrame = enabled;
    applyWindowMode(true);
}

void MainWindow::setControlsOnLeft(bool enabled)
{
    if (m_controlsOnLeft == enabled) return;
    GuiConfig::setBool(QStringLiteral("window_controls_on_left"), enabled);
    m_controlsOnLeft = enabled;
    if (m_titleBar) m_titleBar->setControlsOnLeft(enabled);
    if (m_moreMenu && m_moreMenu->isOpen()) {
        m_moreMenu->rebuild(buildMoreMenuItems());
    }
}

void MainWindow::applyWindowMode(bool recreate)
{
    const bool wasVisible = isVisible();
    const bool wasMax = isMaximized();
    const bool wasFrameless = windowFlags().testFlag(Qt::FramelessWindowHint);
    const int oldMargin = wasFrameless ? Theme::Metrics::shadowMargin : 0;
    const QRect oldGeo = geometry();
    const QSize surfaceSize = oldGeo.size() - QSize(oldMargin * 2, oldMargin * 2);
    if (recreate && wasVisible) hide();
    if (recreate) {
        setWindowFlags(m_useSystemFrame ? Qt::Window
                                        : (Qt::Window | Qt::FramelessWindowHint));
        setAttribute(Qt::WA_TranslucentBackground, !m_useSystemFrame);
    }
    const int margin = m_useSystemFrame ? 0 : Theme::Metrics::shadowMargin;
    m_surface->setNativeFrame(m_useSystemFrame);
    m_titleBar->setVisible(!m_useSystemFrame);
    m_titleBar->setControlsOnLeft(m_controlsOnLeft);
    m_statusBar->setRounded(!m_useSystemFrame && !m_maximized);
    setMinimumSize(800 + margin * 2, 600 + margin * 2);
    if (wasVisible && recreate) {
        if (wasMax) {
            showMaximized();
        } else {
            const QPoint surfaceTopLeft = oldGeo.topLeft() + QPoint(oldMargin, oldMargin);
            const QPoint newTopLeft = surfaceTopLeft - QPoint(margin, margin);
            if (surfaceSize.width() > 0 && surfaceSize.height() > 0) {
                setGeometry(QRect(newTopLeft, surfaceSize + QSize(margin * 2, margin * 2)));
            }
            show();
            raise();
            activateWindow();
        }
    }
    if (m_moreMenu && m_moreMenu->isOpen()) {
        m_moreMenu->setGeometry(rect());
        m_moreMenu->rebuild(buildMoreMenuItems());
    }
}

void MainWindow::connectSignals()
{
    connect(m_client, &DaemonClient::statusReady, this, &MainWindow::handleStatus);
    connect(m_client, &DaemonClient::statusFailed, this,
            [this](const QString &error) { showToast(error, Theme::Tone::Danger); });
    connect(m_client, &DaemonClient::actionFinished, this, &MainWindow::handleActionFinished);
    connect(m_client, &DaemonClient::actionFailed, this, &MainWindow::handleActionFailed);
    connect(m_client, &DaemonClient::doctorReady, this, &MainWindow::handleDoctorReady);
    connect(m_client, &DaemonClient::doctorFailed, this, &MainWindow::handleDoctorFailed);
    connect(m_client, &DaemonClient::qrReady, this, &MainWindow::handleQr);
    connect(m_client, &DaemonClient::updateReady, this, &MainWindow::handleUpdate);

    connect(m_connect, &ConnectPage::openRequested, this, &MainWindow::openUrl);
    connect(m_connect, &ConnectPage::openUsbRequested, this, &MainWindow::openUsb);
    connect(m_connect, &ConnectPage::newScreenRequested, this, &MainWindow::openNewScreen);
    connect(m_connect, &ConnectPage::screensRefreshRequested, m_client,
            &DaemonClient::refreshScreens);
    connect(m_connect, &ConnectPage::pairingsRefreshRequested, m_client,
            &DaemonClient::refreshPairings);
    connect(m_connect, &ConnectPage::closeScreenRequested, m_client,
            &DaemonClient::closeScreen);
    connect(m_connect, &ConnectPage::approvePairingRequested, m_client,
            &DaemonClient::approvePairing);
    connect(m_connect, &ConnectPage::denyPairingRequested, m_client,
            &DaemonClient::denyPairing);
    connect(m_connect, &ConnectPage::revokePairingRequested, m_client,
            &DaemonClient::revokePairing);
    connect(m_client, &DaemonClient::screensReady, m_connect, &ConnectPage::setScreens);
    connect(m_client, &DaemonClient::pairingsReady, m_connect, &ConnectPage::setPairings);
    connect(m_client, &DaemonClient::screensFailed, this,
            [this](const QString &error) { showToast(error, Theme::Tone::Danger); });
    connect(m_client, &DaemonClient::pairingsFailed, this,
            [this](const QString &error) { showToast(error, Theme::Tone::Danger); });
    connect(m_display, &DisplayPage::resolutionApplyRequested, this,
            &MainWindow::applyResolution);
    connect(m_display, &DisplayPage::autostartChanged, this, &MainWindow::applyAutostart);
    connect(m_display, &DisplayPage::profilesRefreshRequested, m_client,
            &DaemonClient::refreshProfiles);
    connect(m_display, &DisplayPage::profileApplyRequested, m_client,
            &DaemonClient::applyProfile);
    connect(m_display, &DisplayPage::profileSaveRequested, m_client,
            &DaemonClient::saveCurrentProfile);
    connect(m_display, &DisplayPage::profileCreateRequested, m_client,
            &DaemonClient::createProfile);
    connect(m_display, &DisplayPage::profileUpdateRequested, m_client,
            &DaemonClient::updateProfile);
    connect(m_display, &DisplayPage::profileDeleteRequested, m_client,
            &DaemonClient::deleteProfile);
    connect(m_client, &DaemonClient::profilesReady, m_display, &DisplayPage::setProfiles);
    connect(m_client, &DaemonClient::profileActionFinished, this,
            [this](const QString &message) {
                showToast(message, Theme::Tone::Success);
                m_client->refreshProfiles();
                m_client->refreshScreens();
            });
    connect(m_client, &DaemonClient::profileActionFailed, this,
            [this](const QString &error) { showToast(error, Theme::Tone::Danger); });
    connect(m_doctor, &DoctorPage::scanRequested, this, &MainWindow::scan);
    connect(m_doctor, &DoctorPage::fixRequested, this, &MainWindow::fix);

    connect(m_nav, &UiKit::NavTabs::currentChanged, this, [this](int index) {
        const int current = m_stack->currentIndex();
        const int direction = index >= current ? 1 : -1;
        m_stack->setCurrentPage(index, direction);
        m_nav->refresh();
    });

    connect(m_tray, &TrayIcon::openRequested, this, &MainWindow::showFromTray);
    connect(m_tray, &TrayIcon::startRequested, this, [this]() {
        if (!m_status.report.running) toggleService();
    });
    connect(m_tray, &TrayIcon::stopRequested, this, [this]() {
        if (m_status.report.running) toggleService();
    });
    connect(m_tray, &TrayIcon::quitRequested, this, &MainWindow::quitApplication);
}

void MainWindow::retranslate()
{
    m_lastHeaderActionKey = -1;
    const bool rtl = I18n::instance().lang() == Lang::Ar;
    QApplication::setLayoutDirection(rtl ? Qt::RightToLeft : Qt::LeftToRight);
    Theme::apply();

    m_startStop->setText(m_status.report.running ? t("stopDisplay") : t("startDisplay"));
    m_startStop->setIcon(Theme::glyph(m_status.report.running ? Theme::Glyph::Stop
                                                              : Theme::Glyph::Play));
    m_restart->setText(t("restartTitle"));
    m_restart->setIcon(Theme::glyph(Theme::Glyph::Restart));
    m_refresh->setText(t("actionRefresh"));
    m_refresh->setIcon(Theme::glyph(Theme::Glyph::Refresh));
    m_quit->setText(t("quit"));
    m_quit->setIcon(Theme::glyph(Theme::Glyph::CloseWindow));
    m_about->setText(t("about"));
    m_about->setIcon(Theme::glyph(Theme::Glyph::Info));
    m_checkUpdates->setText(t("actionCheckUpdates"));
    m_checkUpdates->setIcon(Theme::glyph(Theme::Glyph::Download));
    m_viewConnect->setText(t("tabConnect"));
    m_viewDisplay->setText(escaped(t("tabDisplay")));
    m_viewDoctor->setText(t("tabDoctor"));
    m_openDashboard->setText(t("actionOpenDashboard"));
    m_openDashboard->setIcon(Theme::glyph(Theme::Glyph::Dashboard));

    m_appTagline->setText(t("appTagline"));
    m_updateBar->downloadButton()->setText(t("download"));
    m_updateBar->laterButton()->setText(t("later"));
    m_menuButton->setToolTip(t("moreOptions"));
    m_menuButton->setAccessibleName(t("moreOptions"));

    m_nav->setTabText(0, t("tabConnect"));
    m_nav->setTabText(1, t("tabDisplay"));
    m_nav->setTabText(2, t("tabDoctor"));
    m_nav->refresh();

    m_langEn->setChecked(I18n::instance().lang() == Lang::En);
    m_langAr->setChecked(I18n::instance().lang() == Lang::Ar);

    m_statusBar->setTextDirection(rtl);
    m_titleBar->retranslate();

    m_connect->retranslate();
    m_display->retranslate();
    m_doctor->retranslate();
    m_tray->retranslate();
    refreshUpdateBanner();
    applyState();
    if (m_moreMenu && m_moreMenu->isOpen()) {
        m_moreMenu->setGeometry(rect());
        m_moreMenu->rebuild(buildMoreMenuItems());
    }
}

void MainWindow::showToast(const QString &message, Theme::Tone tone)
{
    if (m_toast) {
        m_toast->showMessage(message, tone);
    }
}

void MainWindow::applyState()
{
    m_connect->update(m_status, m_qr, m_url);
    m_display->update(m_status, m_autostart);
    m_doctor->update(m_status, m_doctorReport, m_hasDoctor);
    m_tray->setState(m_status.report.running, m_status.report.activeClients);

    syncHeaderAction();
    m_statusPill->setStatus(stateKey(), stateText());

    const QString resolution = QStringLiteral("%1 × %2 @ %3 Hz")
                                   .arg(m_status.report.displayWidth)
                                   .arg(m_status.report.displayHeight)
                                   .arg(m_status.report.displayFps);
    m_resolutionLabel->setText(resolution);
    m_portsLabel->setText(QStringLiteral("TCP %1 · UDP %2")
                              .arg(m_status.report.signalingPort)
                              .arg(m_status.udpPort));
    const int clients = m_status.report.activeClients;
    m_clientsLabel->setText(clients == 0
                                ? t("noDevices")
                                : clients == 1
                                      ? t("deviceConnected")
                                      : I18n::instance().format(
                                            QStringLiteral("devicesConnected"), clients));
}

void MainWindow::syncHeaderAction()
{
    if (!m_headerAction) return;
    const bool running = m_status.report.running;
    const int key = (running ? 2 : 0) + (m_headerAction->isEnabled() ? 1 : 0);
    if (key == m_lastHeaderActionKey) return;
    m_lastHeaderActionKey = key;
    m_headerAction->setVariant(running ? QStringLiteral("danger")
                                       : QStringLiteral("primary"));
    m_headerAction->setGlyph(running ? Theme::Glyph::Stop : Theme::Glyph::Play);
    m_headerAction->setText(running ? t("stopDisplay") : t("startDisplay"));
    m_startStop->setText(running ? t("stopDisplay") : t("startDisplay"));
    m_startStop->setIcon(Theme::glyph(running ? Theme::Glyph::Stop : Theme::Glyph::Play));
}

QString MainWindow::stateText() const
{
    if (!m_status.report.running) return t("stopped");
    if (m_status.report.activeClients > 0) return t("streaming");
    return t("ready");
}

QString MainWindow::stateKey() const
{
    if (!m_status.report.running) return QStringLiteral("stopped");
    return m_status.report.activeClients > 0 ? QStringLiteral("streaming")
                                             : QStringLiteral("ready");
}

void MainWindow::toggleService()
{
    m_startStop->setEnabled(false);
    m_restart->setEnabled(false);
    m_headerAction->setEnabled(false);
    m_lastHeaderActionKey = -1;
    syncHeaderAction();
    if (m_status.report.running) {
        showToast(t("toastStopped"), Theme::Tone::Accent);
        m_client->stopService();
    } else {
        showToast(t("toastStarted"), Theme::Tone::Success);
        m_client->startService();
    }
}

void MainWindow::restartService()
{
    m_startStop->setEnabled(false);
    m_restart->setEnabled(false);
    m_headerAction->setEnabled(false);
    m_lastHeaderActionKey = -1;
    syncHeaderAction();
    showToast(t("toastRestart"), Theme::Tone::Accent);
    m_client->restartService();
}

void MainWindow::applyResolution(int width, int height, int fps)
{
    Q_UNUSED(width);
    Q_UNUSED(height);
    Q_UNUSED(fps);
    m_client->setResolution(width, height, fps);
}

void MainWindow::applyAutostart(bool enabled)
{
    QString error;
    if (!DaemonClient::setAutostart(enabled, &error)) {
        m_display->setAutostart(m_autostart);
        showToast(error.isEmpty() ? t("toastAutostartFailed") : error, Theme::Tone::Danger);
        return;
    }
    m_autostart = enabled;
    m_display->setAutostart(enabled);
}

void MainWindow::scan()
{
    m_doctor->setBusy(true, false);
    m_client->runDoctor();
}

void MainWindow::fix()
{
    m_doctor->setBusy(false, true);
    m_client->runDoctorFix();
}

void MainWindow::openUrl(const QString &url)
{
    QString error;
    if (!DaemonClient::openUrl(url, &error)) {
        showToast(error, Theme::Tone::Danger);
    }
}

void MainWindow::openUsb()
{
    openUrl(DaemonClient::usbUrl(m_status, DaemonClient::token()));
}

void MainWindow::openNewScreen()
{
    QUrl url(m_url);
    if (!url.isValid() || url.isEmpty()) return;
    QUrlQuery query(url.query());
    QByteArray bytes(4, '\0');
    for (int index = 0; index < bytes.size(); ++index) {
        bytes[index] = static_cast<char>(QRandomGenerator::global()->bounded(256));
    }
    query.removeAllQueryItems(QStringLiteral("screen"));
    query.addQueryItem(QStringLiteral("screen"), QString::fromLatin1(bytes.toHex()));
    url.setQuery(query);
    openUrl(url.toString());
    QTimer::singleShot(1500, m_client, &DaemonClient::refreshScreens);
}

void MainWindow::handleStatus(const DaemonStatus &status)
{
    m_status = status;
    const QString url = DaemonClient::sessionUrl(status, DaemonClient::token());
    if (url != m_qrUrl || m_qr.isNull()) {
        m_qrUrl = url;
        m_qr = QImage();
        m_client->renderQr(url);
    }
    m_url = url;
    applyState();
}

void MainWindow::handleQr(const QImage &image)
{
    m_qr = image;
    m_connect->setQr(image);
}

void MainWindow::handleActionFinished(const QString &message)
{
    m_display->resolutionApplied();
    m_startStop->setEnabled(true);
    m_restart->setEnabled(true);
    m_headerAction->setEnabled(true);
    m_lastHeaderActionKey = -1;
    syncHeaderAction();
    m_doctor->setBusy(false, false);
    if (!message.isEmpty()) showToast(message, Theme::Tone::Success);
    m_client->refreshStatus();
}

void MainWindow::handleActionFailed(const QString &error)
{
    m_display->resolutionApplied();
    m_startStop->setEnabled(true);
    m_restart->setEnabled(true);
    m_headerAction->setEnabled(true);
    m_lastHeaderActionKey = -1;
    syncHeaderAction();
    m_doctor->setBusy(false, false);
    showToast(error, Theme::Tone::Danger);
}

void MainWindow::handleDoctorReady(const DoctorReport &report)
{
    m_doctorReport = report;
    m_hasDoctor = true;
    m_doctor->setBusy(false, false);
    m_doctor->update(m_status, m_doctorReport, true);
    const QString desktop = report.compositor.isEmpty() ? report.currentDesktop
                                                        : report.compositor;
    if (!desktop.isEmpty()) {
        m_display->setDesktopName(desktop);
        m_connect->setDesktopName(desktop);
    }
}

void MainWindow::handleDoctorFailed(const QString &error)
{
    m_doctor->setBusy(false, false);
    showToast(error.isEmpty() ? t("toastDoctorFailed") : error, Theme::Tone::Danger);
}

void MainWindow::setLanguage(Lang lang)
{
    I18n::instance().setLang(lang);
    retranslate();
}

void MainWindow::quitApplication()
{
    m_quitting = true;
    close();
    QApplication::quit();
}

void MainWindow::showFromTray()
{
    showNormal();
    raise();
    activateWindow();
}

void MainWindow::checkForUpdates()
{
    m_client->checkForUpdates();
}

void MainWindow::handleUpdate(const QString &current, const QString &latest,
                              const QString &url, bool available)
{
    Q_UNUSED(current);
    if (!available) {
        m_updateVersion.clear();
        m_updateUrl.clear();
        m_updateBar->setShown(false);
        return;
    }
    m_updateVersion = latest;
    m_updateUrl = url;
    refreshUpdateBanner();
}

void MainWindow::refreshUpdateBanner()
{
    if (m_updateVersion.isEmpty()) {
        m_updateBar->setShown(false);
        return;
    }
    m_updateBar->setText(t("updateAvailable")
                             .arg(m_updateVersion, QApplication::applicationVersion()));
    m_updateBar->setShown(true);
}

void MainWindow::showAbout()
{
    m_aboutDialog->present();
}

void MainWindow::updateWindowChrome()
{
    const bool maximized = isMaximized();
    if (m_maximized == maximized) return;
    m_maximized = maximized;
    m_surface->setMaximizedState(maximized);
    m_titleBar->setMaximized(maximized);
    m_statusBar->setRounded(!m_useSystemFrame && !maximized);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (!m_quitting && m_tray && m_tray->isAvailable()) {
        hide();
        if (!m_trayNotice) {
            m_tray->showMessage(QStringLiteral("Orbiscreen"), t("statusReadyHeadline"));
            m_trayNotice = true;
        }
        event->ignore();
        return;
    }
    QWidget::closeEvent(event);
}

void MainWindow::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::WindowStateChange) {
        updateWindowChrome();
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (m_toast) m_toast->place();
    if (m_aboutDialog && m_aboutDialog->isVisible()) {
        m_aboutDialog->setGeometry(rect());
    }
    if (m_moreMenu) {
        m_moreMenu->setGeometry(rect());
        if (m_moreMenu->isOpen()) m_moreMenu->rebuild(buildMoreMenuItems());
    }
}
