// Orbiscreen - Qt GUI motion tokens (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#pragma once

class QEasingCurve;

namespace Motion {

void setEnabled(bool enabled);
bool enabled();
int duration(int milliseconds);
int fast();
int normal();
int page();
int slow();
int indeterminate();

QEasingCurve outCubic();
QEasingCurve inOutCubic();
QEasingCurve inOutSine();

}
