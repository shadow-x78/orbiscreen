// Orbiscreen - Qt crisp QR renderer (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "qrview.h"

#include "theme.h"

#include <QEvent>
#include <QPainter>
#include <QSizePolicy>

QrView::QrView(QWidget *parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    setFixedSize(Theme::Metrics::qrTileSize, Theme::Metrics::qrTileSize);
}

void QrView::setMatrix(const QImage &matrix)
{
    m_matrix = matrix;
    update();
}

void QrView::clear()
{
    m_matrix = QImage();
    update();
}

void QrView::setDimmed(bool dimmed)
{
    if (m_dimmed == dimmed) return;
    m_dimmed = dimmed;
    update();
}

QSize QrView::sizeHint() const
{
    return QSize(Theme::Metrics::qrTileSize, Theme::Metrics::qrTileSize);
}

QSize QrView::minimumSizeHint() const
{
    return sizeHint();
}

void QrView::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::PaletteChange || event->type() == QEvent::LanguageChange) {
        update();
    }
}

void QrView::paintEvent(QPaintEvent *)
{
    const Theme::Colors &c = Theme::colors();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRectF card = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    QPen borderPen(c.border, 1.0);
    if (m_dimmed) borderPen.setColor(c.borderStrong);
    painter.setPen(borderPen);
    painter.setBrush(QColor(QStringLiteral("#FFFFFF")));
    painter.drawRoundedRect(card, Theme::Radius::qr, Theme::Radius::qr);

    if (m_matrix.isNull() || m_matrix.width() <= 0) {
        painter.setPen(QPen(m_dimmed ? c.borderStrong : c.muted, 1.4, Qt::SolidLine,
                            Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(QRectF(card.center().x() - 12, card.center().y() - 12, 24, 24));
        return;
    }

    const int modules = m_matrix.width();
    const int quiet = 4;
    const int padded = modules + quiet * 2;
    const qreal inner = 116.0;
    const qreal scale = inner / padded;
    const QPointF origin(card.center().x() - inner / 2.0 + quiet * scale,
                         card.center().y() - inner / 2.0 + quiet * scale);

    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_dimmed ? c.borderStrong : c.qrDark);
    for (int y = 0; y < modules; ++y) {
        const uchar *row = m_matrix.constScanLine(y);
        int run = -1;
        for (int x = 0; x <= modules; ++x) {
            const bool dark = x < modules && row[x] < 128;
            if (dark && run < 0) {
                run = x;
            } else if (!dark && run >= 0) {
                painter.drawRect(QRectF(origin.x() + run * scale, origin.y() + y * scale,
                                        (x - run) * scale, scale));
                run = -1;
            }
        }
    }
}
