#pragma once

#include <QList>
#include <QRectF>
#include <QString>
#include <QWidget>

#include <functional>

#include "theme.h"

class QVariantAnimation;

struct MoreMenuItem {
    enum class Kind { Action, Separator, Submenu, Checkbox };
    Kind kind = Kind::Action;
    QString text;
    qreal menuWidth = 0.0;
    bool active = false;
    Theme::Glyph glyph = Theme::Glyph::Count;
    QString shortcut;
    bool checked = false;
    bool keepOpen = false;
    QList<MoreMenuItem> children;
    std::function<void()> onActivate;
};

class MoreMenuOverlay : public QWidget {
public:
    explicit MoreMenuOverlay(QWidget *parent = nullptr);

    void openMenu(const QList<MoreMenuItem> &items, QWidget *anchorButton);
    void rebuild(const QList<MoreMenuItem> &items);
    void closeMenu();
    bool isOpen() const { return m_open; }
    QRectF panelRect() const { return m_panel; }
    QRectF submenuRect() const { return m_submenu; }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void computeGeometry();
    int itemIndexAt(const QPointF &point, const QRectF &panel) const;
    int submenuIndexAt(const QPointF &point) const;
    QRectF itemRect(const QRectF &panel, int index) const;
    int itemHeight(const MoreMenuItem &item) const;
    void drawPanel(QPainter &painter, const QRectF &panel, const QList<MoreMenuItem> &items,
                   int hovered, int selectedCheckedIndex) const;
    void activate(int index, int subIndex);
    void openSubmenu(int index);
    void closeSubmenu();
    int firstSelectable(int from, int step) const;
    void ensureVisible();

    QList<MoreMenuItem> m_items;
    QWidget *m_anchor = nullptr;
    bool m_open = false;
    int m_hovered = -1;
    int m_hoveredSub = -1;
    int m_openSubmenu = -1;
    QRectF m_panel;
    QRectF m_submenu;
    QVariantAnimation *m_anim = nullptr;
    qreal m_alpha = 0.0;
};
