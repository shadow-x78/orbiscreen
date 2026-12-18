#include "moremenu.h"

#include "i18n.h"
#include "motion.h"
#include "theme.h"

#include <QFocusEvent>
#include <QGraphicsDropShadowEffect>
#include <QFontMetricsF>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QVariantAnimation>

namespace {

constexpr qreal kPanelWidth = 272.0;
constexpr qreal kPanelPadding = 6.0;
constexpr qreal kPanelBorder = 1.0;
constexpr qreal kPanelInset = kPanelPadding + kPanelBorder;
constexpr qreal kRowHeight = 36.0;
constexpr qreal kSeparatorHeight = 13.0;
constexpr qreal kPanelRadius = 12.0;
constexpr qreal kRowRadius = 8.0;
constexpr qreal kGap = 4.0;
constexpr qreal kAnchorDrop = 6.0;

bool containsArabic(const QString &text)
{
    for (const QChar ch : text) {
        if (ch.unicode() >= 0x0600 && ch.unicode() <= 0x06FF) return true;
    }
    return false;
}

QFont labelFontFor(const QString &text)
{
    return containsArabic(text) ? Theme::arabicFont(13) : Theme::latinFont(14);
}

}

MoreMenuOverlay::MoreMenuOverlay(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("MoreMenuOverlay"));
    setAttribute(Qt::WA_TranslucentBackground, true);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20.0);
    shadow->setOffset(0.0, 6.0);
    shadow->setColor(QColor(0x0B, 0x1B, 0x3A, 0x1F));
    setGraphicsEffect(shadow);
    hide();
    m_anim = new QVariantAnimation(this);
    m_anim->setDuration(120);
    m_anim->setEasingCurve(Motion::outCubic());
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
        m_alpha = value.toDouble();
        update();
    });
}

void MoreMenuOverlay::openMenu(const QList<MoreMenuItem> &items, QWidget *anchorButton)
{
    m_items = items;
    m_anchor = anchorButton;
    m_open = true;
    m_openSubmenu = -1;
    m_hoveredSub = -1;
    m_hovered = -1;
    if (parentWidget()) setGeometry(parentWidget()->rect());
    computeGeometry();
    if (window()) window()->installEventFilter(this);
    show();
    raise();
    setFocus(Qt::PopupFocusReason);
    if (Motion::enabled()) {
        m_alpha = 0.0;
        m_anim->stop();
        m_anim->start();
    } else {
        m_alpha = 1.0;
    }
    update();
}

void MoreMenuOverlay::rebuild(const QList<MoreMenuItem> &items)
{
    m_items = items;
    if (m_openSubmenu >= m_items.size()
        || (m_openSubmenu >= 0
            && m_items.at(m_openSubmenu).kind != MoreMenuItem::Kind::Submenu)) {
        m_openSubmenu = -1;
        m_hoveredSub = -1;
    }
    if (m_hovered >= m_items.size()) m_hovered = firstSelectable(0, 1);
    computeGeometry();
    update();
}

void MoreMenuOverlay::closeMenu()
{
    if (window()) window()->removeEventFilter(this);
    m_open = false;
    m_openSubmenu = -1;
    m_hovered = -1;
    m_hoveredSub = -1;
    m_anim->stop();
    m_alpha = 0.0;
    hide();
}

int MoreMenuOverlay::itemHeight(const MoreMenuItem &item) const
{
    return item.kind == MoreMenuItem::Kind::Separator ? int(kSeparatorHeight) : int(kRowHeight);
}

void MoreMenuOverlay::ensureVisible()
{
    computeGeometry();
    update();
}

void MoreMenuOverlay::computeGeometry()
{
    if (!m_anchor || !parentWidget() || !parentWidget()->isAncestorOf(m_anchor)) return;
    const QPoint anchorTopLeft = m_anchor->mapTo(parentWidget(), QPoint(0, 0)) - pos();
    const QRectF anchor(anchorTopLeft, QSizeF(m_anchor->width(), m_anchor->height()));
    qreal totalHeight = kPanelInset * 2.0;
    for (const MoreMenuItem &item : m_items) totalHeight += itemHeight(item);
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    qreal x = rtl ? anchor.left() : anchor.right() - kPanelWidth;
    x = qBound<qreal>(0.0, x, width() - kPanelWidth);
    qreal y = anchor.bottom() + kAnchorDrop;
    if (y + totalHeight > height()) y = qMax<qreal>(0.0, height() - totalHeight);
    m_panel = QRectF(x, y, kPanelWidth, totalHeight);
    m_submenu = QRectF();
    if (m_openSubmenu >= 0 && m_openSubmenu < m_items.size()
        && m_items.at(m_openSubmenu).kind == MoreMenuItem::Kind::Submenu) {
        const MoreMenuItem &menu = m_items.at(m_openSubmenu);
        const QRectF parentRow = itemRect(m_panel, m_openSubmenu);
        const qreal subWidth = menu.menuWidth > 0.0 ? menu.menuWidth : kPanelWidth;
        qreal subHeight = kPanelInset * 2.0;
        for (const MoreMenuItem &child : menu.children) subHeight += itemHeight(child);
        qreal sx = rtl ? m_panel.right() + kGap : m_panel.left() - kGap - subWidth;
        sx = qBound<qreal>(0.0, sx, width() - subWidth);
        qreal sy = parentRow.top() - kPanelInset;
        if (sy < 0.0) sy = 0.0;
        if (sy + subHeight > height()) sy = qMax<qreal>(0.0, height() - subHeight);
        m_submenu = QRectF(sx, sy, subWidth, subHeight);
    }
}

QRectF MoreMenuOverlay::itemRect(const QRectF &panel, int index) const
{
    qreal y = panel.top() + kPanelInset;
    const QList<MoreMenuItem> *list = &m_items;
    if (panel == m_submenu && m_openSubmenu >= 0 && m_openSubmenu < m_items.size()) {
        list = &m_items.at(m_openSubmenu).children;
    }
    for (int i = 0; i < index && i < list->size(); ++i) {
        y += itemHeight(list->at(i));
    }
    return QRectF(panel.left() + kPanelInset, y, panel.width() - kPanelInset * 2.0,
                  list->value(index).kind == MoreMenuItem::Kind::Separator
                      ? kSeparatorHeight
                      : kRowHeight);
}

int MoreMenuOverlay::itemIndexAt(const QPointF &point, const QRectF &panel) const
{
    if (!panel.contains(point)) return -1;
    if (panel == m_submenu && m_openSubmenu >= 0 && m_openSubmenu < m_items.size()) {
        const QList<MoreMenuItem> &children = m_items.at(m_openSubmenu).children;
        for (int i = 0; i < children.size(); ++i) {
            if (itemRect(panel, i).contains(point)) return i;
        }
        return -1;
    }
    for (int i = 0; i < m_items.size(); ++i) {
        if (itemRect(panel, i).contains(point)) return i;
    }
    return -1;
}

int MoreMenuOverlay::submenuIndexAt(const QPointF &point) const
{
    if (m_openSubmenu < 0 || m_submenu.isEmpty()) return -1;
    return itemIndexAt(point, m_submenu);
}

int MoreMenuOverlay::firstSelectable(int from, int step) const
{
    if (m_items.isEmpty()) return -1;
    int index = from;
    for (int guard = 0; guard <= m_items.size(); ++guard) {
        if (index < 0 || index >= m_items.size()) index = (index + m_items.size()) % m_items.size();
        if (m_items.at(index).kind != MoreMenuItem::Kind::Separator) return index;
        index += step;
    }
    return -1;
}

void MoreMenuOverlay::openSubmenu(int index)
{
    if (index < 0 || index >= m_items.size()) return;
    if (m_items.at(index).kind != MoreMenuItem::Kind::Submenu) return;
    if (m_openSubmenu != index) {
        m_openSubmenu = index;
        m_hoveredSub = -1;
        ensureVisible();
    }
}

void MoreMenuOverlay::closeSubmenu()
{
    if (m_openSubmenu < 0) return;
    m_openSubmenu = -1;
    m_hoveredSub = -1;
    ensureVisible();
}

void MoreMenuOverlay::activate(int index, int subIndex)
{
    if (index < 0 || index >= m_items.size()) return;
    if (subIndex < 0) {
        MoreMenuItem item = m_items.at(index);
        if (item.kind == MoreMenuItem::Kind::Separator) return;
        if (item.kind == MoreMenuItem::Kind::Submenu) {
            openSubmenu(index);
            return;
        }
        if (!item.keepOpen) closeMenu();
        if (item.onActivate) item.onActivate();
    } else {
        const MoreMenuItem &parent = m_items.at(index);
        if (subIndex >= parent.children.size()) return;
        MoreMenuItem child = parent.children.at(subIndex);
        if (child.kind == MoreMenuItem::Kind::Separator) return;
        if (!child.keepOpen) closeMenu();
        if (child.onActivate) child.onActivate();
    }
}

void MoreMenuOverlay::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_open) return;
    const QPointF position = event->position();
    const bool overSubmenu = !m_submenu.isEmpty()
        && m_submenu.adjusted(-8, -4, 8, 4).contains(position);
    if (m_openSubmenu >= 0 && overSubmenu) {
        const int sub = submenuIndexAt(position);
        if (sub != m_hoveredSub) {
            m_hoveredSub = sub;
            update();
        }
        return;
    }
    const int mainIndex = itemIndexAt(position, m_panel);
    if (mainIndex >= 0) {
        if (mainIndex != m_hovered) {
            m_hovered = mainIndex;
            m_hoveredSub = -1;
            if (m_items.at(mainIndex).kind == MoreMenuItem::Kind::Submenu) {
                openSubmenu(mainIndex);
            } else if (m_openSubmenu >= 0) {
                closeSubmenu();
            }
            update();
        }
    } else if (m_openSubmenu >= 0 && !overSubmenu
               && !m_panel.adjusted(-2, -2, 2, 2).contains(position)) {
        closeSubmenu();
        m_hovered = -1;
        update();
    }
}

void MoreMenuOverlay::mousePressEvent(QMouseEvent *event)
{
    if (!m_open) return;
    if (event->button() != Qt::LeftButton) return;
    const QPointF position = event->position();
    if (!m_submenu.isEmpty()) {
        const int sub = submenuIndexAt(position);
        if (sub >= 0) {
            activate(m_openSubmenu, sub);
            event->accept();
            return;
        }
    }
    const int mainIndex = itemIndexAt(position, m_panel);
    if (mainIndex >= 0) {
        activate(mainIndex, -1);
        event->accept();
        return;
    }
    closeMenu();
    event->accept();
}

void MoreMenuOverlay::keyPressEvent(QKeyEvent *event)
{
    if (!m_open) return;
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    switch (event->key()) {
    case Qt::Key_Escape:
        if (m_openSubmenu >= 0) {
            closeSubmenu();
        } else {
            closeMenu();
        }
        event->accept();
        return;
    case Qt::Key_Up:
    case Qt::Key_Down: {
        const int step = event->key() == Qt::Key_Down ? 1 : -1;
        if (m_openSubmenu >= 0 && m_hoveredSub >= 0) {
            const int count = m_items.at(m_openSubmenu).children.size();
            int next = m_hoveredSub + step;
            for (int guard = 0; guard < count; ++guard) {
                if (next < 0) next = count - 1;
                if (next >= count) next = 0;
                if (m_items.at(m_openSubmenu).children.at(next).kind
                    != MoreMenuItem::Kind::Separator) {
                    m_hoveredSub = next;
                    break;
                }
                next += step;
            }
        } else if (m_openSubmenu >= 0 && m_hoveredSub < 0) {
            const int count = m_items.at(m_openSubmenu).children.size();
            int next = step > 0 ? 0 : count - 1;
            for (int guard = 0; guard < count; ++guard) {
                if (next < 0) next = count - 1;
                if (next >= count) next = 0;
                if (m_items.at(m_openSubmenu).children.at(next).kind
                    != MoreMenuItem::Kind::Separator) {
                    m_hoveredSub = next;
                    break;
                }
                next += step;
            }
        } else {
            m_hovered = firstSelectable(m_hovered + step, step);
        }
        update();
        event->accept();
        return;
    }
    case Qt::Key_Right:
    case Qt::Key_Left: {
        const bool openKey = rtl ? event->key() == Qt::Key_Left
                                 : event->key() == Qt::Key_Right;
        if (openKey) {
            if (m_hovered >= 0
                && m_items.at(m_hovered).kind == MoreMenuItem::Kind::Submenu) {
                openSubmenu(m_hovered);
                m_hoveredSub = -1;
            }
        } else if (m_openSubmenu >= 0) {
            if (m_hoveredSub >= 0) {
                m_hoveredSub = -1;
            } else {
                closeSubmenu();
            }
        }
        update();
        event->accept();
        return;
    }
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Space:
        if (m_openSubmenu >= 0 && m_hoveredSub >= 0) {
            activate(m_openSubmenu, m_hoveredSub);
        } else if (m_openSubmenu >= 0 && m_hovered >= m_openSubmenu) {
            const int count = m_items.at(m_openSubmenu).children.size();
            int first = -1;
            for (int i = 0; i < count; ++i) {
                if (m_items.at(m_openSubmenu).children.at(i).kind
                    != MoreMenuItem::Kind::Separator) {
                    first = i;
                    break;
                }
            }
            if (first >= 0) activate(m_openSubmenu, first);
        } else if (m_hovered >= 0) {
            activate(m_hovered, -1);
        }
        event->accept();
        return;
    default:
        break;
    }
    QWidget::keyPressEvent(event);
}

void MoreMenuOverlay::leaveEvent(QEvent *event)
{
    QWidget::leaveEvent(event);
}

void MoreMenuOverlay::focusOutEvent(QFocusEvent *event)
{
    QWidget::focusOutEvent(event);
    if (m_open) closeMenu();
}

bool MoreMenuOverlay::eventFilter(QObject *watched, QEvent *event)
{
    if (m_open && watched == window() && event->type() == QEvent::WindowDeactivate) {
        closeMenu();
        return true;
    }
    return QWidget::eventFilter(watched, event);
}


void MoreMenuOverlay::drawPanel(QPainter &painter, const QRectF &panel,
                                const QList<MoreMenuItem> &items, int hovered,
                                int openSubmenuIndex) const
{
    Q_UNUSED(openSubmenuIndex);
    const Theme::Colors &c = Theme::colors();
    const bool rtl = layoutDirection() == Qt::RightToLeft;
    QPainterPath panelPath;
    panelPath.addRoundedRect(panel.adjusted(0.5, 0.5, -0.5, -0.5),
                             kPanelRadius, kPanelRadius);
    painter.fillPath(panelPath, c.surface);
    painter.setPen(QPen(c.border, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(panelPath);

    const QFont shortcutFont = Theme::latinFont(12);
    qreal y = panel.top() + kPanelInset;
    for (int i = 0; i < items.size(); ++i) {
        const MoreMenuItem &item = items.at(i);
        const qreal height = itemHeight(item);
        const QRectF row(panel.left() + kPanelInset, y, panel.width() - kPanelInset * 2.0,
                         height);
        y += height;
        if (item.kind == MoreMenuItem::Kind::Separator) {
            painter.setPen(QPen(c.border, 1.0));
            painter.drawLine(QPointF(row.left() + 10.0, row.center().y()),
                             QPointF(row.right() - 10.0, row.center().y()));
            continue;
        }
        const bool isOpenParent = i == m_openSubmenu && item.kind == MoreMenuItem::Kind::Submenu;
        const bool highlight = item.active || isOpenParent || i == hovered;
        if (highlight) {
            QPainterPath rowPath;
            rowPath.addRoundedRect(row, kRowRadius, kRowRadius);
            painter.fillPath(rowPath, (item.active || isOpenParent) ? c.accentSoft
                                                                     : c.surfaceHover);
        }
        const QColor foreground = c.text;
        const QColor chevronColor = isOpenParent ? c.accent : c.muted;
        const qreal iconSlot = 16.0;
        const qreal gap = 10.0;
        const qreal pad = 10.0;
        qreal textLeft = row.left() + pad;
        qreal textRight = row.right() - pad;
        if (item.kind == MoreMenuItem::Kind::Checkbox) {
            const QRectF box(rtl ? row.right() - pad - iconSlot : row.left() + pad,
                             row.center().y() - iconSlot / 2.0, iconSlot, iconSlot);
            QPainterPath boxPath;
            boxPath.addRoundedRect(box, 4.0, 4.0);
            if (item.checked) {
                painter.fillPath(boxPath, c.accent);
                painter.setPen(QPen(c.accent, 1.0));
                painter.drawPath(boxPath);
                Theme::paintGlyph(&painter, Theme::Glyph::MenuCheck,
                                  box.adjusted(2.0, 2.0, -2.0, -2.0), c.accentText);
            } else {
                painter.setPen(QPen(c.borderStrong, 1.5));
                painter.setBrush(Qt::NoBrush);
                painter.drawPath(boxPath);
            }
            if (rtl) textRight -= iconSlot + gap;
            else textLeft += iconSlot + gap;
        } else if (item.glyph != Theme::Glyph::Count) {
            const QRectF iconRect(rtl ? row.right() - pad - iconSlot : row.left() + pad,
                                  row.center().y() - iconSlot / 2.0, iconSlot, iconSlot);
            Theme::paintGlyph(&painter, item.glyph, iconRect, foreground);
            if (rtl) textRight -= iconSlot + gap;
            else textLeft += iconSlot + gap;
        }

        const QFont lf = labelFontFor(item.text);
        painter.setFont(lf);
        const QFontMetricsF fm(lf);
        qreal reservedRight = 0.0;
        if (item.kind == MoreMenuItem::Kind::Submenu) {
            reservedRight = 16.0;
        } else if (!item.shortcut.isEmpty()) {
            const QFontMetricsF sfm(shortcutFont);
            reservedRight = sfm.horizontalAdvance(item.shortcut);
        }
        if (rtl) textLeft += reservedRight;
        else textRight -= reservedRight;
        painter.setPen(foreground);
        const QString elided = fm.elidedText(item.text, Qt::ElideRight,
                                             qMax<qreal>(0.0, textRight - textLeft));
        painter.drawText(QRectF(textLeft, row.top(), qMax<qreal>(0.0, textRight - textLeft),
                                row.height()),
                         (rtl ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter, elided);

        if (item.kind == MoreMenuItem::Kind::Submenu) {
            const qreal chevronWidth = 6.0;
            const qreal chevronHeight = 13.0;
            const qreal cx = rtl ? row.left() + pad : row.right() - pad - chevronWidth;
            const QRectF chevronRect(cx, row.center().y() - chevronHeight / 2.0,
                                     chevronWidth, chevronHeight);
            Theme::paintGlyph(&painter, rtl ? Theme::Glyph::ChevronLeft
                                            : Theme::Glyph::ChevronRight,
                              chevronRect, chevronColor);
        } else if (!item.shortcut.isEmpty()) {
            painter.setFont(shortcutFont);
            const QFontMetricsF sfm(shortcutFont);
            const qreal width = sfm.horizontalAdvance(item.shortcut);
            painter.setPen(c.muted);
            const QRectF shortcutRect(rtl ? row.left() + pad : row.right() - pad - width,
                                      row.top(), width, row.height());
            painter.drawText(shortcutRect,
                             (rtl ? Qt::AlignLeft : Qt::AlignRight) | Qt::AlignVCenter,
                             item.shortcut);
        }
    }
}

void MoreMenuOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    if (!m_open) return;
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setOpacity(qBound<qreal>(0.0, m_alpha, 1.0));
    drawPanel(painter, m_panel, m_items, m_hovered, m_openSubmenu);
    if (m_openSubmenu >= 0 && m_openSubmenu < m_items.size() && !m_submenu.isEmpty()) {
        drawPanel(painter, m_submenu, m_items.at(m_openSubmenu).children,
                  m_hoveredSub, -1);
    }
}
