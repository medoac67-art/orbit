#include "AppController.h"

#include <QCoreApplication>
#include <QDir>
#include <QSet>
#include <QStandardPaths>
#include <QUrl>
#include <QtConcurrent>

#include "core/Scanner.h"
#include "platform/ShellMode.h"

namespace orbit {

namespace {
QString normalizePath(const QString& pathOrUrl) {
    const QUrl url(pathOrUrl);
    return url.isLocalFile() ? url.toLocalFile() : pathOrUrl;
}
}  // namespace

AppController::AppController(QObject* parent)
    : QObject(parent), m_hw(HardwareInfo::detect()) {
    m_windowed = QCoreApplication::arguments().contains("--windowed");
    m_autostart = ShellMode::isAutostartEnabled();

    connect(&m_launcher, &Launcher::started, this, [this](qint64) {
        m_gamepad.setActive(false);
        setRunning(true);
    });
    connect(&m_launcher, &Launcher::finished, this, [this](qint64 id, qint64 seconds, int) {
        m_gamepad.setActive(true);
        if (id > 0) {
            m_db.addPlaytime(id, seconds);
            if (auto g = m_db.game(id)) m_games.updateGame(*g);
        }
        setRunning(false);
    });
    connect(&m_launcher, &Launcher::failed, this, &AppController::notify);

    connect(&m_scanWatcher, &QFutureWatcher<QList<ScanResult>>::finished, this, [this] {
        for (const auto& r : m_scanWatcher.result()) m_db.syncPlatform(r.platformId, r.games);
        reloadGames();
        setScanning(false);
    });
}

void AppController::start() {
    if (!m_config.load()) emit notify(tr("Could not load emulator configuration"));
    const QString dbPath =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/orbit.db";
    if (!m_db.open(dbPath)) emit notify(tr("Could not open the game database"));
    m_gamepad.initialize();
    m_games.setFilter(m_currentTab);
    emit platformsChanged();
    reloadGames();
    rescan();
}

QString AppController::coversDir() {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/covers";
}

QVariantList AppController::platformsInfo() const {
    QVariantList list;
    for (const auto& p : m_config.platforms()) {
        QVariantMap m;
        m["id"] = p.id;
        m["name"] = p.name;
        m["romDir"] = p.romDir;
        m["emulatorPath"] = p.emulator.path;
        list << m;
    }
    return list;
}

void AppController::reloadGames() {
    QHash<QString, QString> names;
    for (const auto& p : m_config.platforms()) names.insert(p.id, p.name);
    m_games.setPlatformNames(names);
    m_games.setGames(m_db.games());
    rebuildTabs();
}

void AppController::rebuildTabs() {
    QSet<QString> present;
    QList<Game> all = m_db.games();
    for (const auto& g : all) present.insert(g.platformId);

    auto tab = [](const QString& id, const QString& name) {
        QVariantMap m;
        m["id"] = id;
        m["name"] = name;
        return QVariant(m);
    };
    QVariantList tabs;
    tabs << tab("recent", tr("Recent")) << tab("favorites", tr("Favorites"))
         << tab("all", tr("All Games"));
    QSet<QString> ids{"recent", "favorites", "all"};
    for (const auto& p : m_config.platforms())
        if (present.contains(p.id)) {
            tabs << tab(p.id, p.name);
            ids.insert(p.id);
        }
    m_tabs = tabs;
    emit tabsChanged();
    if (!ids.contains(m_currentTab)) selectTab("all");
}

void AppController::selectTab(const QString& id) {
    if (id == m_currentTab && m_games.filter() == id) return;
    m_currentTab = id;
    m_games.setFilter(id);
    emit currentTabChanged();
}

void AppController::launch(int row) {
    if (m_launcher.isRunning()) return;
    const auto game = m_games.gameAt(row);
    if (!game) return;
    const Platform* platform = m_config.find(game->platformId);
    if (!platform) {
        emit notify(tr("Unknown platform: %1").arg(game->platformId));
        return;
    }
    QString error;
    if (!m_launcher.launch(*game, *platform, m_hw.tier(), &error)) emit notify(error);
}

void AppController::toggleFavorite(int row) {
    const auto game = m_games.gameAt(row);
    if (!game) return;
    m_db.setFavorite(game->id, !game->favorite);
    if (auto g = m_db.game(game->id)) m_games.updateGame(*g);
}

void AppController::rescan() {
    if (m_scanning) return;
    setScanning(true);
    const auto platforms = m_config.platforms();
    const auto covers = coversDir();
    m_scanWatcher.setFuture(QtConcurrent::run([platforms, covers] {
        QList<ScanResult> results;
        for (const auto& p : platforms) {
            if (p.romDir.isEmpty()) {
                results.push_back({p.id, {}});  // nothing configured: clear stale entries
            } else if (QDir(p.romDir).exists()) {  // skip unplugged drives, keep their games
                results.push_back({p.id, Scanner::scanPlatform(p, covers)});
            }
        }
        return results;
    }));
}

void AppController::setRomDir(const QString& platformId, const QString& pathOrUrl) {
    if (auto* p = m_config.find(platformId)) {
        p->romDir = normalizePath(pathOrUrl);
        m_config.save();
        emit platformsChanged();
        rescan();
    }
}

void AppController::setEmulatorPath(const QString& platformId, const QString& pathOrUrl) {
    if (auto* p = m_config.find(platformId)) {
        p->emulator.path = normalizePath(pathOrUrl);
        m_config.save();
        emit platformsChanged();
    }
}

void AppController::setAutostart(bool enabled) {
    if (ShellMode::setAutostart(enabled)) {
        m_autostart = enabled;
        emit autostartChanged();
    } else {
        emit notify(tr("Autostart is only available on Windows"));
    }
}

void AppController::quit() {
    m_launcher.stop();
    QCoreApplication::quit();
}

void AppController::setRunning(bool running) {
    if (m_running == running) return;
    m_running = running;
    emit runningChanged();
}

void AppController::setScanning(bool scanning) {
    if (m_scanning == scanning) return;
    m_scanning = scanning;
    emit scanningChanged();
}

}  // namespace orbit
