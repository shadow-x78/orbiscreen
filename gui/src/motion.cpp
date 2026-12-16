// Orbiscreen - Qt GUI motion tokens (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "motion.h"

#include <QEasingCurve>
#include <QString>

namespace {

bool initialEnabled()
{
    const QString value = qEnvironmentVariable("ORBISCREEN_REDUCE_MOTION").trimmed().toLower();
    return !(value == QStringLiteral("1") || value == QStringLiteral("true")
             || value == QStringLiteral("yes") || value == QStringLiteral("on"));
}

bool g_enabled = initialEnabled();

}

namespace Motion {

void setEnabled(bool enabled)
{
    g_enabled = enabled;
}

bool enabled()
{
    return g_enabled;
}

int duration(int milliseconds)
{
    return g_enabled ? milliseconds : 0;
}

int fast()
{
    return duration(120);
}

int normal()
{
    return duration(180);
}

int page()
{
    return duration(200);
}

int slow()
{
    return duration(260);
}

int indeterminate()
{
    return g_enabled ? 1400 : 0;
}

QEasingCurve outCubic()
{
    return QEasingCurve(QEasingCurve::OutCubic);
}

QEasingCurve inOutCubic()
{
    return QEasingCurve(QEasingCurve::InOutCubic);
}

QEasingCurve inOutSine()
{
    return QEasingCurve(QEasingCurve::InOutSine);
}

}
