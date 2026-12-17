// Orbiscreen - Qt GUI entry point (GPL-3.0-or-later) https://github.com/shadow-x78/orbiscreen

#include "i18n.h"
#include "mainwindow.h"
#include "theme.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>

namespace {

void quarantineLegacyBinary(const QString &path, const QString &currentPath)
{
    const QFileInfo info(path);
    if (!info.exists() && !info.isSymLink()) return;
    const QString canonicalCurrent = QFileInfo(currentPath).canonicalFilePath();
    const QString canonicalLegacy = info.canonicalFilePath();
    if (!canonicalCurrent.isEmpty() && canonicalLegacy == canonicalCurrent) return;
    const QString backup = path + QStringLiteral(".legacy-bak");
    if (QFileInfo::exists(backup)) QFile::remove(backup);
    if (!QFile::rename(path, backup)) QFile::remove(path);
}

void cleanupLegacyLaunchers()
{
    const QString appPath = QCoreApplication::applicationFilePath();
    const bool packaged = appPath.startsWith(QStringLiteral("/usr/bin/"))
        || appPath.startsWith(QStringLiteral("/usr/local/bin/"));
    if (!packaged) return;
    const QString dataHome = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    const QDir appDir(dataHome + QStringLiteral("/applications"));
    const bool systemDesktop =
        QFileInfo::exists(QStringLiteral("/usr/share/applications/com.orbiscreen.host.desktop"));
    const QStringList legacyNames = {
        QStringLiteral("orbiscreen.gui.desktop"),
        QStringLiteral("orbiscreen.desktop"),
    };
    for (const QString &name : legacyNames) {
        const QString path = appDir.filePath(name);
        QFile file(path);
        if (!file.exists()) continue;
        if (file.open(QIODevice::ReadOnly)) {
            const QByteArray content = file.readAll();
            file.close();
            if (content.contains("orbiscreen-gui") || content.contains("orbiscreen start")) {
                QFile::remove(path);
            }
        }
    }
    if (systemDesktop) {
        QFile::remove(appDir.filePath(QStringLiteral("com.orbiscreen.host.desktop")));
    }
    const QString localBin = QDir::homePath() + QStringLiteral("/.local/bin/");
    quarantineLegacyBinary(localBin + QStringLiteral("orbiscreen-gui"), appPath);
    quarantineLegacyBinary(localBin + QStringLiteral("orbiscreen"),
                           QStringLiteral("/usr/bin/orbiscreen"));
    if (appDir.exists()) {
        QProcess::startDetached(QStringLiteral("update-desktop-database"),
                                {appDir.absolutePath()});
    }
}

}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationVersion(QStringLiteral(ORBISCREEN_VERSION));
    cleanupLegacyLaunchers();
    Theme::apply();
    I18n::instance().load();
    Theme::apply();

    auto *window = new MainWindow;
    window->setAttribute(Qt::WA_DeleteOnClose);
    window->show();
    return app.exec();
}
