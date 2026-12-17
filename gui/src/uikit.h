// Orbiscreen - Qt GUI reusable widgets (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

#include <QAbstractButton>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QList>
#include <QMenu>
#include <QScrollArea>
#include <QStackedWidget>
#include <QString>
#include <QWidget>

#include "theme.h"

class QHBoxLayout;
class QPropertyAnimation;
class QTimer;
class QVBoxLayout;
class QVariantAnimation;

namespace UiKit {

class OrbiButton;

class GlyphWidget : public QWidget {
    Q_OBJECT

public:
    explicit GlyphWidget(Theme::Glyph glyph, int size = 20, const QColor &color = QColor(),
                         QWidget *parent = nullptr);

    void setGlyph(Theme::Glyph glyph);
    void setColor(const QColor &color);
    void setGlyphSize(int size);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QColor resolvedColor() const;

    Theme::Glyph m_glyph;
    QColor m_color;
    int m_size;
};

class LogoWidget : public QWidget {
    Q_OBJECT

public:
    explicit LogoWidget(int size = 44, QWidget *parent = nullptr);

    void setLogoSize(int size);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_size;
};

class IconTile : public QWidget {
    Q_OBJECT

public:
    explicit IconTile(Theme::Glyph glyph, Theme::Tone tone = Theme::Tone::Accent,
                      int size = Theme::Metrics::iconTileSize, QWidget *parent = nullptr);

    void setGlyph(Theme::Glyph glyph);
    void setTone(Theme::Tone tone);
    void setTileSize(int size);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Theme::Glyph m_glyph;
    Theme::Tone m_tone;
    int m_size;
};

class Card : public QFrame {
    Q_OBJECT

public:
    Card(Theme::Glyph glyph, const QString &title, QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setIconGlyph(Theme::Glyph glyph);
    void setIconTone(Theme::Tone tone);
    void setBodySpacing(int spacing);
    void setSpacing(int spacing);
    void setPadding(int padding);
    void setHeaderStretch(bool enabled);
    void addHeaderWidget(QWidget *widget, int stretch = 0);
    QVBoxLayout *body() const { return m_body; }
    QHBoxLayout *headerLayout() const { return m_headerLayout; }

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    IconTile *m_icon = nullptr;
    QLabel *m_title = nullptr;
    QHBoxLayout *m_headerLayout = nullptr;
    QVBoxLayout *m_body = nullptr;
};

class OrbiButton : public QAbstractButton {
    Q_OBJECT
    Q_PROPERTY(qreal hoverProgress READ hoverProgress WRITE setHoverProgress)
    Q_PROPERTY(qreal rotation READ rotation WRITE setRotation)

public:
    explicit OrbiButton(const QString &text, Theme::Glyph glyph = Theme::Glyph::Count,
                        const QString &variant = QStringLiteral("secondary"), bool small = false,
                        QWidget *parent = nullptr);

    void setText(const QString &text);
    void setVariant(const QString &variant);
    void setGlyph(Theme::Glyph glyph);
    void setSmall(bool small);
    void setBusy(bool busy);
    bool isBusy() const { return m_busy; }

    qreal hoverProgress() const { return m_hoverProgress; }
    void setHoverProgress(qreal progress);
    qreal rotation() const { return m_rotation; }
    void setRotation(qreal rotation);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void pushButtonPress();
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    void animateHover(bool hovered);

    QString m_text;
    Theme::Glyph m_glyph;
    QString m_variant;
    bool m_small = false;
    bool m_busy = false;
    qreal m_hoverProgress = 0.0;
    qreal m_rotation = 0.0;
    QPropertyAnimation *m_hoverAnim = nullptr;
    QPropertyAnimation *m_rotateAnim = nullptr;
};

class Switch : public QAbstractButton {
    Q_OBJECT
    Q_PROPERTY(qreal progress READ progress WRITE setProgress)

public:
    explicit Switch(bool checked = false, QWidget *parent = nullptr);

    qreal progress() const { return m_progress; }
    void setProgress(qreal progress);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void checkStateSet() override;
    void nextCheckState() override;
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    void animateTo(bool checked);
    qreal m_progress = 0.0;
    QPropertyAnimation *m_anim = nullptr;
};

class Select : public QComboBox {
    Q_OBJECT

public:
    explicit Select(QWidget *parent = nullptr);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
};

class IndeterminateProgress : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal phase READ phase WRITE setPhase)

public:
    explicit IndeterminateProgress(QWidget *parent = nullptr);

    void setRunning(bool running);
    bool isRunning() const { return m_running; }
    qreal phase() const { return m_phase; }
    void setPhase(qreal phase);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return QSize(0, 4); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void syncAnimation();
    bool m_running = false;
    qreal m_phase = 0.0;
    QPropertyAnimation *m_anim = nullptr;
};

class Badge : public QWidget {
    Q_OBJECT

public:
    explicit Badge(const QString &text, QWidget *parent = nullptr);

    void setText(const QString &text);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    QString m_text;
};

class StatusPill : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal morph READ morph WRITE setMorph)

public:
    explicit StatusPill(QWidget *parent = nullptr);

    void setStatus(const QString &state, const QString &text);
    QString state() const { return m_state; }
    qreal morph() const { return m_morph; }
    void setMorph(qreal value);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    bool event(QEvent *event) override;

private:
    void animateMorph();
    QString m_state;
    QString m_text;
    QColor m_fromSoft;
    QColor m_fromBorder;
    QColor m_fromDot;
    QColor m_toSoft;
    QColor m_toBorder;
    QColor m_toDot;
    qreal m_morph = 1.0;
    QPropertyAnimation *m_anim = nullptr;
};

class PageHeader : public QWidget {
    Q_OBJECT

public:
    struct Metric {
        QWidget *widget = nullptr;
        QLabel *caption = nullptr;
        QLabel *value = nullptr;
    };

    explicit PageHeader(QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setSubtitle(const QString &subtitle);
    QString title() const;
    Metric addMetric(const QString &caption);
    void setMetric(const Metric &metric, const QString &value, Theme::Tone tone);
    QLabel *titleLabel() const { return m_title; }
    QLabel *subtitleLabel() const { return m_subtitle; }

signals:
    void retranslated();

private:
    QLabel *m_title = nullptr;
    QLabel *m_subtitle = nullptr;
    QHBoxLayout *m_metricsLayout = nullptr;
};

class PageScroll : public QScrollArea {
    Q_OBJECT

public:
    explicit PageScroll(QWidget *parent = nullptr);

    QVBoxLayout *contentLayout() const { return m_layout; }
    void setGutter(int gutter);
    void setMaxContentWidth(int width);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void updateColumnWidth();
    QWidget *m_content = nullptr;
    QVBoxLayout *m_layout = nullptr;
    int m_gutter = Theme::Metrics::pageGutter;
    int m_maxWidth = Theme::Metrics::contentMaxWidth;
};

class ResponsiveColumns : public QWidget {
    Q_OBJECT

public:
    explicit ResponsiveColumns(int columns = 2, QWidget *parent = nullptr);

    void addWidget(QWidget *widget, int weight = 1);
    int activeColumns() const { return m_activeColumns; }
    void setBreakpoint(int width);
    void setGap(int gap);

signals:
    void columnsChanged(int columns);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void relayout(int columns);
    QGridLayout *m_grid = nullptr;
    QList<QWidget *> m_widgets;
    QList<int> m_weights;
    int m_maxColumns;
    int m_breakpoint = Theme::Metrics::breakpointTwoColumns;
    int m_gap = Theme::Metrics::gridGap;
    int m_activeColumns = 0;
    bool m_relayouting = false;
};

class NavTabs : public QWidget {
    Q_OBJECT

public:
    explicit NavTabs(QWidget *parent = nullptr);

    void addTab(const QString &text, Theme::Glyph glyph);
    void setTabText(int index, const QString &text);
    void setTabGlyph(int index, Theme::Glyph glyph);

    int currentIndex() const { return m_current; }
    void setCurrentIndex(int index);
    int count() const { return m_tabs.size(); }
    void refresh();

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

signals:
    void currentChanged(int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void changeEvent(QEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    struct Tab {
        QString text;
        Theme::Glyph glyph = Theme::Glyph::Count;
    };
    QList<QRectF> tabRects() const;
    void animateIndicator();
    int tabAt(const QPointF &position) const;

    QList<Tab> m_tabs;
    int m_current = 0;
    int m_hover = -1;
    QRectF m_indicator;
    QVariantAnimation *m_anim = nullptr;
};

class PageStack : public QStackedWidget {
    Q_OBJECT

public:
    explicit PageStack(QWidget *parent = nullptr);

    void addPage(QWidget *page);
    void setCurrentPage(int index, int direction = 0);

private:
    bool m_switching = false;
};

class ToastHost : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal appearance READ appearance WRITE setAppearance)

public:
    explicit ToastHost(QWidget *parent = nullptr);

    void showMessage(const QString &text, Theme::Tone tone = Theme::Tone::Accent);
    void place();
    qreal appearance() const { return m_appearance; }
    void setAppearance(qreal value);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void fadeOut();
    QString m_text;
    Theme::Tone m_tone = Theme::Tone::Accent;
    qreal m_appearance = 0.0;
    QPropertyAnimation *m_anim = nullptr;
    QTimer *m_timer = nullptr;
    bool m_hiding = false;
};

class AboutDialog : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal appearance READ appearance WRITE setAppearance)

public:
    explicit AboutDialog(QWidget *parent = nullptr);

    void present();
    qreal appearance() const { return m_appearance; }
    void setAppearance(qreal value);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void closeDialog();
    QRectF cardRect() const;
    QRectF linkRect() const;
    OrbiButton *m_close = nullptr;
    qreal m_appearance = 0.0;
    QPropertyAnimation *m_anim = nullptr;
    bool m_open = false;
};

class OrbiMenu : public QMenu {
    Q_OBJECT

public:
    explicit OrbiMenu(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;
};

Card *card(Theme::Glyph glyph, const QString &title, QWidget *parent = nullptr);

QLabel *label(const QString &text, const QString &role = QString(), bool wrap = false);
QLabel *caption(const QString &text, bool wrap = false);
QLabel *headline(const QString &text, bool wrap = false);
QLabel *valueLabel(bool leadingEdge = false);

OrbiButton *button(const QString &text, const QString &variant = QString());
OrbiButton *button(const QString &text, Theme::Glyph glyph, const QString &variant = QString());
OrbiButton *iconButton(Theme::Glyph glyph, const QString &tooltip, int glyphSize = 18);
Select *comboBox();
Switch *toggle(bool checked = false);

Badge *stepBadge(const QString &text, QWidget *parent = nullptr);
QFrame *divider();
QFrame *separator(bool vertical = false);

void revealWidget(QWidget *widget, int delayMs = 0, int durationMs = 220);
void setWidgetOpacity(QWidget *widget, qreal target, int durationMs = 160);
void repolish(QWidget *widget);

}
