#pragma once

#include "theme.h"

class QPainter;

namespace DesignIcons {
void paint(QPainter *painter, Theme::Glyph glyph, const QRectF &rect, const QColor &color);
}
