#pragma once

#include <QString>
#include <optional>

namespace GuiConfig {

QString settingsPath();
bool boolValue(const QString &key, bool fallback);
std::optional<bool> optionalBool(const QString &key);
std::optional<QString> optionalString(const QString &key);
void setBool(const QString &key, bool value);
void setString(const QString &key, const QString &value);
bool systemUsesTiling();

}
