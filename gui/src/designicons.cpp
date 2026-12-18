// Orbiscreen - FigCraft vector icon table (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "designicons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>

namespace {

void buildPath(QPainterPath &path, int ref)
{
    switch (ref) {
    case 0: {
        path.moveTo(10.00000, 0.00000);
        path.lineTo(16.00000, 0.00000);
        path.lineTo(16.00000, 6.00000);
        path.moveTo(16.00000, 0.00000);
        path.lineTo(7.00000, 9.00000);
        path.moveTo(14.00000, 10.00000);
        path.lineTo(14.00000, 14.00000);
        path.cubicTo(14.00000, 15.10457, 13.10457, 16.00000, 12.00000, 16.00000);
        path.lineTo(2.00000, 16.00000);
        path.cubicTo(0.89543, 16.00000, 0.00000, 15.10457, 0.00000, 14.00000);
        path.lineTo(0.00000, 4.00000);
        path.cubicTo(0.00000, 2.89543, 0.89543, 2.00000, 2.00000, 2.00000);
        path.lineTo(6.00000, 2.00000);
        break;
    }
    case 1: {
        path.moveTo(16.00082, 8.00643);
        path.cubicTo(15.99782, 11.82285, 13.29946, 15.10573, 9.55583, 15.84755);
        path.cubicTo(5.81220, 16.58937, 2.06585, 14.58353, 0.60773, 11.05664);
        path.cubicTo(-0.85038, 7.52975, 0.38580, 3.46400, 3.56034, 1.34565);
        path.cubicTo(6.73488, -0.77269, 10.96370, -0.35369, 13.66082, 2.34643);
        path.moveTo(16.00082, 0.00643);
        path.lineTo(16.00082, 5.00643);
        path.lineTo(11.00082, 5.00643);
        break;
    }
    case 2: {
        path.moveTo(0.00000, 5.00000);
        path.lineTo(4.50000, 9.50000);
        path.lineTo(14.00000, 0.00000);
        break;
    }
    case 3: {
        path.moveTo(7.00000, 7.00000);
        path.lineTo(16.00000, 7.00000);
        path.cubicTo(17.10457, 7.00000, 18.00000, 7.89543, 18.00000, 9.00000);
        path.lineTo(18.00000, 18.00000);
        path.cubicTo(18.00000, 19.10457, 17.10457, 20.00000, 16.00000, 20.00000);
        path.lineTo(7.00000, 20.00000);
        path.cubicTo(5.89543, 20.00000, 5.00000, 19.10457, 5.00000, 18.00000);
        path.lineTo(5.00000, 9.00000);
        path.cubicTo(5.00000, 7.89543, 5.89543, 7.00000, 7.00000, 7.00000);
        path.moveTo(3.00000, 13.00000);
        path.lineTo(2.00000, 13.00000);
        path.cubicTo(0.89543, 13.00000, 0.00000, 12.10457, 0.00000, 11.00000);
        path.lineTo(0.00000, 2.00000);
        path.cubicTo(0.00000, 0.89543, 0.89543, 0.00000, 2.00000, 0.00000);
        path.lineTo(11.00000, 0.00000);
        path.cubicTo(12.10457, 0.00000, 13.00000, 0.89543, 13.00000, 2.00000);
        path.lineTo(13.00000, 3.00000);
        break;
    }
    case 4: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(6.00000, 6.00000);
        path.lineTo(12.00000, 0.00000);
        break;
    }
    case 5: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(12.00000, 0.00000);
        break;
    }
    case 6: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(12.00000, 0.00000);
        path.lineTo(12.00000, 12.00000);
        path.lineTo(0.00000, 12.00000);
        path.lineTo(0.00000, 0.00000);
        break;
    }
    case 7: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(12.00000, 12.00000);
        path.moveTo(12.00000, 0.00000);
        path.lineTo(0.00000, 12.00000);
        break;
    }
    case 8: {
        path.moveTo(1.50000, 0.00000);
        path.lineTo(11.50000, 0.00000);
        path.cubicTo(12.32843, 0.00000, 13.00000, 0.67157, 13.00000, 1.50000);
        path.lineTo(13.00000, 10.50000);
        path.cubicTo(13.00000, 11.32843, 12.32843, 12.00000, 11.50000, 12.00000);
        path.lineTo(1.50000, 12.00000);
        path.cubicTo(0.67157, 12.00000, 0.00000, 11.32843, 0.00000, 10.50000);
        path.lineTo(0.00000, 1.50000);
        path.cubicTo(0.00000, 0.67157, 0.67157, 0.00000, 1.50000, 0.00000);
        path.closeSubpath();
        break;
    }
    case 9: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(0.01000, 0.00000);
        path.moveTo(7.00000, 0.00000);
        path.lineTo(7.01000, 0.00000);
        path.moveTo(14.00000, 0.00000);
        path.lineTo(14.01000, 0.00000);
        break;
    }
    case 10: {
        path.moveTo(2.00000, 0.00000);
        path.lineTo(10.00000, 0.00000);
        path.cubicTo(11.10457, 0.00000, 12.00000, 0.89543, 12.00000, 2.00000);
        path.lineTo(12.00000, 16.00000);
        path.cubicTo(12.00000, 17.10457, 11.10457, 18.00000, 10.00000, 18.00000);
        path.lineTo(2.00000, 18.00000);
        path.cubicTo(0.89543, 18.00000, 0.00000, 17.10457, 0.00000, 16.00000);
        path.lineTo(0.00000, 2.00000);
        path.cubicTo(0.00000, 0.89543, 0.89543, 0.00000, 2.00000, 0.00000);
        path.moveTo(5.00000, 15.00000);
        path.lineTo(7.00000, 15.00000);
        break;
    }
    case 11: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(18.00000, 0.00000);
        path.lineTo(18.00000, 11.00000);
        path.lineTo(0.00000, 11.00000);
        path.lineTo(0.00000, 0.00000);
        path.moveTo(5.00000, 15.00000);
        path.lineTo(13.00000, 15.00000);
        path.moveTo(9.00000, 11.00000);
        path.lineTo(9.00000, 15.00000);
        break;
    }
    case 12: {
        path.moveTo(0.00000, 5.00000);
        path.lineTo(4.00000, 5.00000);
        path.lineTo(6.00000, 0.00000);
        path.lineTo(10.00000, 10.00000);
        path.lineTo(12.00000, 5.00000);
        path.lineTo(18.00000, 5.00000);
        break;
    }
    case 13: {
        path.moveTo(0.00000, 3.39181);
        path.cubicTo(5.52601, -1.13060, 13.47399, -1.13060, 19.00000, 3.39181);
        path.moveTo(3.00000, 6.89181);
        path.cubicTo(6.81235, 3.88676, 12.18765, 3.88676, 16.00000, 6.89181);
        path.moveTo(6.00000, 10.39181);
        path.cubicTo(8.09157, 8.88968, 10.90843, 8.88968, 13.00000, 10.39181);
        path.moveTo(9.50000, 13.39181);
        path.lineTo(9.51000, 13.39181);
        break;
    }
    case 15: {
        path.moveTo(12.00000, 0.00000);
        path.lineTo(16.00000, 0.00000);
        path.cubicTo(17.10457, 0.00000, 18.00000, 0.89543, 18.00000, 2.00000);
        path.lineTo(18.00000, 16.00000);
        path.cubicTo(18.00000, 17.10457, 17.10457, 18.00000, 16.00000, 18.00000);
        path.lineTo(12.00000, 18.00000);
        path.moveTo(7.00000, 14.00000);
        path.lineTo(12.00000, 9.00000);
        path.lineTo(7.00000, 4.00000);
        path.moveTo(12.00000, 9.00000);
        path.lineTo(0.00000, 9.00000);
        break;
    }
    case 16: {
        path.moveTo(18.00000, 9.00000);
        path.cubicTo(18.00000, 13.97056, 13.97056, 18.00000, 9.00000, 18.00000);
        path.cubicTo(4.02944, 18.00000, 0.00000, 13.97056, 0.00000, 9.00000);
        path.cubicTo(-0.00000, 4.02944, 4.02944, 0.00000, 9.00000, 0.00000);
        path.cubicTo(13.97056, -0.00000, 18.00000, 4.02944, 18.00000, 9.00000);
        path.moveTo(9.00000, 8.00000);
        path.lineTo(9.00000, 13.00000);
        path.moveTo(9.00000, 5.00000);
        path.lineTo(9.01000, 5.00000);
        break;
    }
    case 18: {
        path.moveTo(3.01967, 7.50000);
        path.lineTo(3.01967, 2.00000);
        path.cubicTo(3.01967, 0.89543, 3.91510, 0.00000, 5.01967, 0.00000);
        path.cubicTo(6.12424, -0.00000, 7.01967, 0.89543, 7.01967, 2.00000);
        path.lineTo(7.01967, 7.50000);
        path.moveTo(7.01967, 7.50000);
        path.lineTo(7.01967, 5.50000);
        path.cubicTo(7.01967, 4.39543, 7.91510, 3.50000, 9.01967, 3.50000);
        path.cubicTo(10.12424, 3.50000, 11.01967, 4.39543, 11.01967, 5.50000);
        path.lineTo(11.01967, 7.50000);
        path.moveTo(11.01967, 7.50000);
        path.lineTo(11.01967, 6.50000);
        path.cubicTo(11.01967, 5.39543, 11.91510, 4.50000, 13.01967, 4.50000);
        path.cubicTo(14.12424, 4.50000, 15.01967, 5.39543, 15.01967, 6.50000);
        path.lineTo(15.01967, 12.50000);
        path.cubicTo(15.01967, 15.81371, 12.33338, 18.50000, 9.01967, 18.50000);
        path.lineTo(8.01967, 18.50000);
        path.cubicTo(5.94647, 18.43153, 4.05570, 17.29707, 3.01967, 15.50000);
        path.lineTo(0.01967, 10.50000);
        path.cubicTo(-0.08776, 9.73859, 0.25085, 8.98301, 0.89065, 8.55648);
        path.cubicTo(1.53046, 8.12994, 2.35815, 8.10798, 3.01967, 8.50000);
        path.lineTo(5.01967, 10.50000);
        path.lineTo(5.01967, 7.50000);
        break;
    }
    case 19: {
        path.moveTo(0.00000, 16.12132);
        path.lineTo(1.00000, 12.12132);
        path.lineTo(12.50000, 0.62132);
        path.cubicTo(13.32843, -0.20711, 14.67157, -0.20711, 15.50000, 0.62132);
        path.cubicTo(16.32843, 1.44975, 16.32843, 2.79289, 15.50000, 3.62132);
        path.lineTo(4.00000, 15.12132);
        path.lineTo(0.00000, 16.12132);
        path.moveTo(10.00000, 3.12132);
        path.lineTo(13.00000, 6.12132);
        break;
    }
    case 20: {
        path.moveTo(4.00000, 4.00000);
        path.lineTo(14.00000, 4.00000);
        path.lineTo(14.00000, 14.00000);
        path.lineTo(4.00000, 14.00000);
        path.lineTo(4.00000, 4.00000);
        path.moveTo(7.00000, 0.00000);
        path.lineTo(7.00000, 4.00000);
        path.moveTo(11.00000, 0.00000);
        path.lineTo(11.00000, 4.00000);
        path.moveTo(7.00000, 14.00000);
        path.lineTo(7.00000, 18.00000);
        path.moveTo(11.00000, 14.00000);
        path.lineTo(11.00000, 18.00000);
        path.moveTo(0.00000, 7.00000);
        path.lineTo(4.00000, 7.00000);
        path.moveTo(0.00000, 11.00000);
        path.lineTo(4.00000, 11.00000);
        path.moveTo(14.00000, 7.00000);
        path.lineTo(18.00000, 7.00000);
        path.moveTo(14.00000, 11.00000);
        path.lineTo(18.00000, 11.00000);
        break;
    }
    case 21: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(7.00000, 0.00000);
        path.lineTo(7.00000, 7.00000);
        path.lineTo(0.00000, 7.00000);
        path.lineTo(0.00000, 0.00000);
        path.moveTo(9.00000, 0.00000);
        path.lineTo(16.00000, 0.00000);
        path.lineTo(16.00000, 7.00000);
        path.lineTo(9.00000, 7.00000);
        path.lineTo(9.00000, 0.00000);
        path.moveTo(0.00000, 9.00000);
        path.lineTo(7.00000, 9.00000);
        path.lineTo(7.00000, 16.00000);
        path.lineTo(0.00000, 16.00000);
        path.lineTo(0.00000, 9.00000);
        path.moveTo(9.00000, 9.00000);
        path.lineTo(16.00000, 9.00000);
        path.lineTo(16.00000, 16.00000);
        path.lineTo(9.00000, 16.00000);
        path.lineTo(9.00000, 9.00000);
        break;
    }
    case 22: {
        path.moveTo(18.00000, 9.00000);
        path.cubicTo(18.00000, 13.97056, 13.97056, 18.00000, 9.00000, 18.00000);
        path.cubicTo(4.02944, 18.00000, 0.00000, 13.97056, 0.00000, 9.00000);
        path.cubicTo(-0.00000, 4.02944, 4.02944, 0.00000, 9.00000, 0.00000);
        path.cubicTo(13.97056, -0.00000, 18.00000, 4.02944, 18.00000, 9.00000);
        path.moveTo(5.00000, 9.50000);
        path.lineTo(7.70000, 12.20000);
        path.lineTo(13.00000, 6.50000);
        break;
    }
    case 23: {
        path.moveTo(9.00000, 0.00000);
        path.lineTo(18.00000, 16.00000);
        path.lineTo(0.00000, 16.00000);
        path.lineTo(9.00000, 0.00000);
        path.moveTo(9.00000, 6.00000);
        path.lineTo(9.00000, 10.00000);
        path.moveTo(9.00000, 13.00000);
        path.lineTo(9.01000, 13.00000);
        break;
    }
    case 24: {
        path.moveTo(6.80000, 0.00000);
        path.lineTo(13.60000, 3.70000);
        path.lineTo(6.80000, 7.40000);
        path.lineTo(0.00000, 3.70000);
        path.lineTo(6.80000, 0.00000);
        path.moveTo(0.00000, 7.20000);
        path.lineTo(6.80000, 10.90000);
        path.lineTo(13.60000, 7.20000);
        path.moveTo(0.00000, 10.50000);
        path.lineTo(6.80000, 14.20000);
        path.lineTo(13.60000, 10.50000);
        break;
    }
    case 25: {
        path.moveTo(1.70000, 0.00000);
        path.lineTo(13.30000, 0.00000);
        path.cubicTo(14.23888, 0.00000, 15.00000, 0.76112, 15.00000, 1.70000);
        path.lineTo(15.00000, 7.30000);
        path.cubicTo(15.00000, 8.23888, 14.23888, 9.00000, 13.30000, 9.00000);
        path.lineTo(1.70000, 9.00000);
        path.cubicTo(0.76112, 9.00000, 0.00000, 8.23888, 0.00000, 7.30000);
        path.lineTo(0.00000, 1.70000);
        path.cubicTo(0.00000, 0.76112, 0.76112, 0.00000, 1.70000, 0.00000);
        path.moveTo(5.00000, 12.20000);
        path.lineTo(10.00000, 12.20000);
        path.moveTo(7.50000, 9.00000);
        path.lineTo(7.50000, 12.20000);
        break;
    }
    case 26: {
        path.moveTo(6.75000, 0.00000);
        path.lineTo(6.75000, 13.50000);
        path.moveTo(6.75000, 10.80000);
        path.lineTo(11.70000, 9.00000);
        path.lineTo(11.70000, 5.85000);
        path.moveTo(6.75000, 12.60000);
        path.lineTo(1.80000, 11.25000);
        path.lineTo(1.80000, 8.55000);
        path.moveTo(6.75000, 18.00000);
        path.cubicTo(7.99264, 18.00000, 9.00000, 16.99264, 9.00000, 15.75000);
        path.cubicTo(9.00000, 14.50736, 7.99264, 13.50000, 6.75000, 13.50000);
        path.cubicTo(5.50736, 13.50000, 4.50000, 14.50736, 4.50000, 15.75000);
        path.cubicTo(4.50000, 16.99264, 5.50736, 18.00000, 6.75000, 18.00000);
        path.moveTo(10.35000, 3.15000);
        path.lineTo(10.35000, 5.85000);
        path.lineTo(13.05000, 5.85000);
        path.lineTo(13.05000, 3.15000);
        path.lineTo(10.35000, 3.15000);
        path.moveTo(4.95000, 1.80000);
        path.lineTo(6.75000, 0.00000);
        path.lineTo(8.55000, 1.80000);
        path.moveTo(1.80000, 8.10000);
        path.cubicTo(2.79411, 8.10000, 3.60000, 7.29411, 3.60000, 6.30000);
        path.cubicTo(3.60000, 5.30589, 2.79411, 4.50000, 1.80000, 4.50000);
        path.cubicTo(0.80589, 4.50000, 0.00000, 5.30589, 0.00000, 6.30000);
        path.cubicTo(0.00000, 7.29411, 0.80589, 8.10000, 1.80000, 8.10000);
        break;
    }
    case 27: {
        path.moveTo(1.00000, 0.00000);
        path.lineTo(8.00000, 0.00000);
        path.cubicTo(8.55228, 0.00000, 9.00000, 0.44772, 9.00000, 1.00000);
        path.lineTo(9.00000, 6.00000);
        path.cubicTo(9.00000, 6.55228, 8.55228, 7.00000, 8.00000, 7.00000);
        path.lineTo(1.00000, 7.00000);
        path.cubicTo(0.44772, 7.00000, 0.00000, 6.55228, 0.00000, 6.00000);
        path.lineTo(0.00000, 1.00000);
        path.cubicTo(0.00000, 0.44772, 0.44772, 0.00000, 1.00000, 0.00000);
        path.closeSubpath();
        break;
    }
    case 28: {
        path.moveTo(12.00000, 6.00000);
        path.cubicTo(12.00000, 9.31371, 9.31371, 12.00000, 6.00000, 12.00000);
        path.cubicTo(2.68629, 12.00000, 0.00000, 9.31371, 0.00000, 6.00000);
        path.cubicTo(-0.00000, 2.68629, 2.68629, 0.00000, 6.00000, 0.00000);
        path.cubicTo(7.68000, 0.00000, 9.29000, 0.67000, 10.50000, 1.83000);
        path.lineTo(12.00000, 3.33000);
        path.moveTo(12.00000, 0.00000);
        path.lineTo(12.00000, 3.33000);
        path.lineTo(8.67000, 3.33000);
        break;
    }
    case 29: {
        path.moveTo(0.00000, 6.00000);
        path.cubicTo(0.00000, 9.31371, 2.68629, 12.00000, 6.00000, 12.00000);
        path.cubicTo(9.31371, 12.00000, 12.00000, 9.31371, 12.00000, 6.00000);
        path.cubicTo(12.00000, 2.68629, 9.31371, 0.00000, 6.00000, 0.00000);
        path.cubicTo(4.32000, 0.00000, 2.71000, 0.67000, 1.50000, 1.83000);
        path.lineTo(0.00000, 3.33000);
        path.moveTo(0.00000, 0.00000);
        path.lineTo(0.00000, 3.33000);
        path.lineTo(3.33000, 3.33000);
        break;
    }
    case 30: {
        path.moveTo(1.00000, 0.00000);
        path.lineTo(11.00000, 0.00000);
        path.cubicTo(11.55228, 0.00000, 12.00000, 0.44772, 12.00000, 1.00000);
        path.lineTo(12.00000, 8.00000);
        path.cubicTo(12.00000, 8.55228, 11.55228, 9.00000, 11.00000, 9.00000);
        path.lineTo(1.00000, 9.00000);
        path.cubicTo(0.44772, 9.00000, 0.00000, 8.55228, 0.00000, 8.00000);
        path.lineTo(0.00000, 1.00000);
        path.cubicTo(0.00000, 0.44772, 0.44772, 0.00000, 1.00000, 0.00000);
        path.moveTo(5.00000, 0.00000);
        path.lineTo(5.00000, 9.00000);
        path.moveTo(5.00000, 4.50000);
        path.lineTo(12.00000, 4.50000);
        break;
    }
    case 31: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(6.00000, 6.50000);
        path.lineTo(0.00000, 13.00000);
        break;
    }
    case 32: {
        path.moveTo(5.00000, 0.00000);
        path.lineTo(5.00000, 7.00000);
        path.moveTo(2.00000, 4.30000);
        path.lineTo(5.00000, 7.30000);
        path.lineTo(8.00000, 4.30000);
        path.moveTo(0.00000, 10.30000);
        path.lineTo(10.00000, 10.30000);
        break;
    }
    case 33: {
        path.moveTo(6.25000, 0.00000);
        path.cubicTo(9.66430, 0.02754, 12.41372, 2.81042, 12.39995, 6.22480);
        path.cubicTo(12.38618, 9.63918, 9.61441, 12.39980, 6.20000, 12.39980);
        path.cubicTo(2.78559, 12.39980, 0.01382, 9.63918, 0.00005, 6.22480);
        path.cubicTo(-0.01372, 2.81042, 2.73571, 0.02754, 6.15000, 0.00000);
        path.lineTo(6.25000, 0.00000);
        path.moveTo(6.25000, 5.40000);
        path.lineTo(6.25000, 9.40000);
        path.moveTo(6.25000, 3.00000);
        path.lineTo(6.25000, 3.10000);
        break;
    }
    case 34: {
        path.moveTo(0.00000, 0.00000);
        path.lineTo(9.00000, 9.00000);
        path.moveTo(9.00000, 0.00000);
        path.lineTo(0.00000, 9.00000);
        break;
    }
    case 35: {
        path.moveTo(6.00000, 0.00000);
        path.lineTo(0.00000, 6.50000);
        path.lineTo(6.00000, 13.00000);
        break;
    }
    case 36: {
        path.moveTo(0.00000, 3.40000);
        path.lineTo(3.20000, 6.40000);
        path.lineTo(9.40000, 0.00000);
        break;
    }
    default:
        break;
    }
}

struct Def { int ref; qreal w; qreal h; qreal stroke; bool filled; };

Def defFor(Theme::Glyph glyph)
{
    switch (glyph) {
    case Theme::Glyph::Play: return {-1, 11.000000, 14.000000, 1.000000, true};
    case Theme::Glyph::Stop: return {8, 13.000000, 12.000000, 1.000000, true};
    case Theme::Glyph::Restart: return {28, 12.000000, 12.000000, 1.600000, false};
    case Theme::Glyph::Refresh: return {1, 16.000820, 16.000924, 1.750000, false};
    case Theme::Glyph::Dashboard: return {30, 12.000000, 9.000000, 1.600000, false};
    case Theme::Glyph::Phone: return {10, 12.000000, 18.000000, 1.750000, false};
    case Theme::Glyph::Monitor: return {11, 18.000000, 15.000000, 1.750000, false};
    case Theme::Glyph::Doctor: return {12, 18.000000, 10.000000, 1.750000, false};
    case Theme::Glyph::Wifi: return {13, 19.000000, 13.391813, 1.750000, false};
    case Theme::Glyph::Usb: return {26, 13.050000, 18.000000, 1.750000, false};
    case Theme::Glyph::Copy: return {3, 18.000000, 20.000000, 1.750000, false};
    case Theme::Glyph::ExternalLink: return {0, 16.000000, 16.000000, 1.750000, false};
    case Theme::Glyph::Check: return {22, 18.000000, 18.000000, 1.750000, false};
    case Theme::Glyph::CheckMark: return {2, 14.000000, 9.500000, 2.000000, false};
    case Theme::Glyph::Warning: return {23, 18.000000, 16.000000, 1.750000, false};
    case Theme::Glyph::Info: return {33, 12.400000, 12.400000, 1.600000, false};
    case Theme::Glyph::Download: return {32, 10.000000, 10.300000, 1.600000, false};
    case Theme::Glyph::More: return {9, 14.010000, 0.000000, 2.600000, false};
    case Theme::Glyph::Chevron: return {4, 12.000000, 6.000000, 1.750000, false};
    case Theme::Glyph::ChevronRight: return {31, 6.000000, 13.000000, 1.700000, false};
    case Theme::Glyph::ChevronLeft: return {35, 6.000000, 13.000000, 1.700000, false};
    case Theme::Glyph::Chip: return {20, 18.000000, 18.000000, 1.750000, false};
    case Theme::Glyph::Pen: return {19, 16.121320, 16.121320, 1.750000, false};
    case Theme::Glyph::Touch: return {18, 15.019667, 18.500000, 1.750000, false};
    case Theme::Glyph::Login: return {15, 18.000000, 18.000000, 1.750000, false};
    case Theme::Glyph::Layers: return {24, 13.600000, 14.200000, 1.750000, false};
    case Theme::Glyph::Minimize: return {5, 12.000000, 0.000000, 2.000000, false};
    case Theme::Glyph::Maximize: return {6, 12.000000, 12.000000, 1.700000, false};
    case Theme::Glyph::Restore: return {6, 12.000000, 12.000000, 1.700000, false};
    case Theme::Glyph::CloseWindow: return {7, 12.000000, 12.000000, 1.750000, false};
    case Theme::Glyph::Results: return {21, 16.000000, 16.000000, 1.750000, false};
    case Theme::Glyph::Guide: return {16, 18.000000, 18.000000, 1.750000, false};
    case Theme::Glyph::Mirror: return {25, 15.000000, 12.200000, 1.750000, false};
    case Theme::Glyph::MenuStop: return {27, 9.000000, 7.000000, 1.000000, true};
    case Theme::Glyph::MenuRestart: return {28, 12.000000, 12.000000, 1.600000, false};
    case Theme::Glyph::MenuRefresh: return {29, 12.000000, 12.000000, 1.600000, false};
    case Theme::Glyph::MenuDashboard: return {30, 12.000000, 9.000000, 1.600000, false};
    case Theme::Glyph::MenuUpdates: return {32, 10.000000, 10.300000, 1.600000, false};
    case Theme::Glyph::MenuAbout: return {33, 12.400000, 12.400000, 1.600000, false};
    case Theme::Glyph::MenuQuit: return {34, 9.000000, 9.000000, 1.750000, false};
    case Theme::Glyph::MenuCheck: return {36, 9.400000, 6.400000, 1.900000, false};
    default: return {-2, 0.0, 0.0, 0.0, false};
    }
}

}

namespace DesignIcons {

void paint(QPainter *painter, Theme::Glyph glyph, const QRectF &rect, const QColor &color)
{
    if (!painter || glyph == Theme::Glyph::Count) return;
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    if (glyph == Theme::Glyph::Error) {
        const qreal scale = qMin(rect.width(), rect.height()) / 24.0;
        if (scale <= 0.0) {
            painter->restore();
            return;
        }
        painter->translate(rect.x() + (rect.width() - 24.0 * scale) / 2.0,
                           rect.y() + (rect.height() - 24.0 * scale) / 2.0);
        painter->scale(scale, scale);
        QPen pen(color, 1.75, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
        painter->drawEllipse(QPointF(12.0, 12.0), 8.4, 8.4);
        painter->drawLine(QPointF(9.1, 9.1), QPointF(14.9, 14.9));
        painter->drawLine(QPointF(14.9, 9.1), QPointF(9.1, 14.9));
        painter->restore();
        return;
    }
    const Def def = defFor(glyph);
    if (def.ref == -2) {
        painter->restore();
        return;
    }
    if (def.ref == -1) {
        const qreal scale = qMin<qreal>(1.0, qMin(rect.width() / def.w, rect.height() / def.h));
        const QRectF target(rect.x() + (rect.width() - def.w * scale) / 2.0,
                            rect.y() + (rect.height() - def.h * scale) / 2.0,
                            def.w * scale, def.h * scale);
        QPolygonF tri;
        tri << QPointF(target.left(), target.top())
            << QPointF(target.right(), target.center().y())
            << QPointF(target.left(), target.bottom());
        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawPolygon(tri);
        painter->restore();
        return;
    }
    qreal scale = 1.0;
    if (def.w > 0.0) scale = qMin(scale, rect.width() / def.w);
    if (def.h > 0.0) scale = qMin(scale, rect.height() / def.h);
    if (scale <= 0.0) { painter->restore(); return; }
    painter->translate(rect.x() + (rect.width() - def.w * scale) / 2.0,
                       rect.y() + (rect.height() - def.h * scale) / 2.0);
    painter->scale(scale, scale);
    QPainterPath path;
    buildPath(path, def.ref);
    if (def.filled) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawPath(path);
    } else {
        QPen pen(color, def.stroke, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);
        painter->drawPath(path);
    }
    painter->restore();
}

}
