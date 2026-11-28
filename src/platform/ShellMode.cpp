#include "platform/ShellMode.h"

#include <QCoreApplication>
#include <QDir>
#include <QSettings>

namespace orbit::ShellMode {

#ifdef Q_OS_WIN
namespace {
const char* kRunKey = "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run";
}
#endif

bool isAutostartEnabled() {
#ifdef Q_OS_WIN
    QSettings s(kRunKey, QSettings::NativeFormat);
    return s.contains("Orbit");
#else
    return false;
#endif
}

bool setAutostart(bool enabled) {
#ifdef Q_OS_WIN
    QSettings s(kRunKey, QSettings::NativeFormat);
    if (enabled)
        s.setValue("Orbit",
                   "\"" + QDir::toNativeSeparators(QCoreApplication::applicationFilePath()) + "\"");
    else
        s.remove("Orbit");
    s.sync();
    return s.status() == QSettings::NoError;
#else
    Q_UNUSED(enabled);
    return false;
#endif
}

}  // namespace orbit::ShellMode
