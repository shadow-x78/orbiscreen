#include "guiconfig.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QStandardPaths>

namespace {

QString configHome()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
}

QJsonObject loadObject()
{
    QFile file(GuiConfig::settingsPath());
    if (!file.open(QIODevice::ReadOnly)) return QJsonObject();
    return QJsonDocument::fromJson(file.readAll()).object();
}

void saveObject(const QJsonObject &object)
{
    const QString path = GuiConfig::settingsPath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) return;
    file.write(QJsonDocument(object).toJson(QJsonDocument::Indented));
}

QString runGsettings(const QString &schema, const QString &key)
{
    QProcess process;
    process.start(QStringLiteral("gsettings"), {QStringLiteral("get"), schema, key});
    if (!process.waitForFinished(1500)) {
        process.kill();
        return QString();
    }
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
        return QString();
    }
    return QString::fromUtf8(process.readAllStandardOutput()).trimmed();
}

bool kdeButtonsOnLeft()
{
    const QString path = configHome() + QStringLiteral("/kdeglobals");
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QString section;
    const QList<QByteArray> lines = file.readAll().split('\n');
    for (const QByteArray &raw : lines) {
        const QString line = QString::fromUtf8(raw).trimmed();
        if (line.startsWith('[') && line.endsWith(']')) {
            section = line.mid(1, line.size() - 2);
            continue;
        }
        if (section == QStringLiteral("org.kde.kdecoration2")) {
            if (line.startsWith(QStringLiteral("ButtonsOnLeft="))) {
                const QString value = line.section('=', 1).trimmed();
                return !value.isEmpty() && (value.contains('X') || value.contains('M') || value.contains('I'));
            }
        } else if (section == QStringLiteral("General")) {
            if (line.startsWith(QStringLiteral("Layout="))) {
                const QString value = line.section('=', 1).trimmed().toLower();
                const int close = value.indexOf(QStringLiteral("close"));
                const int min = value.indexOf(QStringLiteral("min"));
                const int max = value.indexOf(QStringLiteral("max"));
                if (close >= 0) {
                    if (min < 0 && max < 0) return true;
                    return close < min || close < max;
                }
            }
        }
    }
    return false;
}

bool kdeTilingScriptEnabled()
{
    const QString path = configHome() + QStringLiteral("/kwinrc");
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    static const QStringList tilingScripts = {
        QStringLiteral("krohnkite"),
        QStringLiteral("polonium"),
        QStringLiteral("bismuth"),
        QStringLiteral("kzones"),
        QStringLiteral("karousel"),
        QStringLiteral("mousetiler"),
        QStringLiteral("tilemanager"),
        QStringLiteral("kwin-tiling"),
        QStringLiteral("gridtiling"),
        QStringLiteral("tiler"),
        QStringLiteral("tile"),
    };
    QString section;
    const QList<QByteArray> lines = file.readAll().split('\n');
    for (const QByteArray &raw : lines) {
        const QString line = QString::fromUtf8(raw).trimmed();
        if (line.startsWith('[') && line.endsWith(']')) {
            section = line.mid(1, line.size() - 2);
            continue;
        }
        if (section != QStringLiteral("Plugins")) continue;
        const int eq = line.indexOf('=');
        if (eq <= 0) continue;
        QString key = line.left(eq).trimmed().toLower();
        const QString value = line.mid(eq + 1).trimmed().toLower();
        if (value != QStringLiteral("true") && value != QStringLiteral("1")
            && value != QStringLiteral("yes") && value != QStringLiteral("on")) {
            continue;
        }
        if (key.endsWith(QStringLiteral("enabled"))) key.chop(7);
        if (key.endsWith(QStringLiteral("_enabled"))) key.chop(8);
        if (tilingScripts.contains(key)) return true;
    }
    return false;
}

bool tilingEnvironment()
{
    static const QStringList tilingWms = {
        QStringLiteral("sway"),
        QStringLiteral("hyprland"),
        QStringLiteral("niri"),
        QStringLiteral("i3"),
        QStringLiteral("bspwm"),
        QStringLiteral("xmonad"),
        QStringLiteral("awesome"),
        QStringLiteral("qtile"),
        QStringLiteral("dwm"),
        QStringLiteral("river"),
        QStringLiteral("herbstluftwm"),
        QStringLiteral("leftwm"),
        QStringLiteral("spectrwm"),
        QStringLiteral("wmii"),
        QStringLiteral("stumpwm"),
    };
    const QList<QByteArray> desktopVars = {
        qgetenv("XDG_CURRENT_DESKTOP"),
        qgetenv("XDG_SESSION_DESKTOP"),
        qgetenv("DESKTOP_SESSION"),
    };
    for (const QByteArray &raw : desktopVars) {
        const QString value = QString::fromUtf8(raw).toLower();
        for (const QString &wm : tilingWms) {
            if (value.contains(wm)) return true;
        }
    }
    static const char *const socketVars[] = {
        "SWAYSOCK",
        "HYPRLAND_INSTANCE_SIGNATURE",
        "NIRI_SOCKET",
        "I3SOCK",
        "BSPWM_SOCKET",
        "RIVER_SOCKET",
        "QTILE_IPC",
        "HERBST",
    };
    for (const char *name : socketVars) {
        if (!qEnvironmentVariableIsEmpty(name)) return true;
    }
    return kdeTilingScriptEnabled();
}

bool gnomeButtonsOnLeft()
{
    const QString layout = runGsettings(QStringLiteral("org.gnome.desktop.wm.preferences"),
                                        QStringLiteral("button-layout"));
    if (layout.isEmpty()) return false;
    const QString left = layout.section(':', 0, 0);
    return left.contains(QStringLiteral("close"), Qt::CaseInsensitive)
        || left.contains(QStringLiteral("minimize"), Qt::CaseInsensitive)
        || left.contains(QStringLiteral("maximize"), Qt::CaseInsensitive);
}

}

namespace GuiConfig {

QString settingsPath()
{
    return configHome() + QStringLiteral("/orbiscreen/gui.json");
}

bool hasKey(const QString &key)
{
    return loadObject().contains(key);
}

bool boolValue(const QString &key, bool fallback)
{
    const QJsonObject object = loadObject();
    if (!object.contains(key)) return fallback;
    return object.value(key).toBool(fallback);
}

std::optional<bool> optionalBool(const QString &key)
{
    const QJsonObject object = loadObject();
    if (!object.contains(key)) return std::nullopt;
    const QJsonValue value = object.value(key);
    if (!value.isBool()) return std::nullopt;
    return value.toBool();
}

void setBool(const QString &key, bool value)
{
    QJsonObject object = loadObject();
    object.insert(key, value);
    saveObject(object);
}

void setString(const QString &key, const QString &value)
{
    QJsonObject object = loadObject();
    object.insert(key, value);
    saveObject(object);
}

bool systemWindowControlsOnLeft()
{
    const QString desktop = qEnvironmentVariable("XDG_CURRENT_DESKTOP").toLower();
    if (desktop.contains(QStringLiteral("kde"))) {
        return kdeButtonsOnLeft();
    }
    if (desktop.contains(QStringLiteral("gnome")) || desktop.contains(QStringLiteral("unity"))
        || desktop.contains(QStringLiteral("cinnamon")) || desktop.contains(QStringLiteral("mate"))) {
        return gnomeButtonsOnLeft();
    }
    if (kdeButtonsOnLeft()) return true;
    return gnomeButtonsOnLeft();
}

bool systemUsesTiling()
{
    return tilingEnvironment();
}

}
