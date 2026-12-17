#pragma once

#include <QString>
#include <optional>

namespace GuiConfig {

QString settingsPath();
bool hasKey(const QString &key);
bool boolValue(const QString &key, bool fallback);
std::optional<bool> optionalBool(const QString &key);
void setBool(const QString &key, bool value);
void setString(const QString &key, const QString &value);
bool systemWindowControlsOnLeft();
bool systemUsesTiling();

}
