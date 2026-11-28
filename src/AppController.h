#pragma once

#include <QFutureWatcher>
#include <QObject>
#include <QVariantList>

#include "core/Config.h"
#include "core/Database.h"
#include "core/Launcher.h"
#include "input/GamepadManager.h"
#include "models/GameListModel.h"
#include "platform/HardwareInfo.h"

namespace orbit {

struct ScanResult {
    QString platformId;
    QList<Game> games;
};

// The single object exposed to QML as "App".
class AppController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QObject* gamesModel READ gamesModel CONSTANT)
    Q_PROPERTY(QObject* gamepad READ gamepad CONSTANT)
    Q_PROPERTY(QVariantList tabs READ tabs NOTIFY tabsChanged)
    Q_PROPERTY(QVariantList platformsInfo READ platformsInfo NOTIFY platformsChanged)
    Q_PROPERTY(QString currentTab READ currentTab NOTIFY currentTabChanged)
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(bool scanning READ scanning NOTIFY scanningChanged)
    Q_PROPERTY(bool autostart READ autostart NOTIFY autostartChanged)
    Q_PROPERTY(bool lowEnd READ lowEnd CONSTANT)
    Q_PROPERTY(bool windowed READ windowed CONSTANT)
    Q_PROPERTY(QString hardwareSummary READ hardwareSummary CONSTANT)

public:
    explicit AppController(QObject* parent = nullptr);

    void start();

    QObject* gamesModel() { return &m_games; }
    QObject* gamepad() { return &m_gamepad; }
    QVariantList tabs() const { return m_tabs; }
    QVariantList platformsInfo() const;
    QString currentTab() const { return m_currentTab; }
    bool running() const { return m_running; }
    bool scanning() const { return m_scanning; }
    bool autostart() const { return m_autostart; }
    bool lowEnd() const { return m_hw.tier() == "low"; }
    bool windowed() const { return m_windowed; }
    QString hardwareSummary() const { return m_hw.summary(); }

    Q_INVOKABLE void selectTab(const QString& id);
    Q_INVOKABLE void launch(int row);
    Q_INVOKABLE void toggleFavorite(int row);
    Q_INVOKABLE void rescan();
    Q_INVOKABLE void setRomDir(const QString& platformId, const QString& pathOrUrl);
    Q_INVOKABLE void setEmulatorPath(const QString& platformId, const QString& pathOrUrl);
    Q_INVOKABLE void setAutostart(bool enabled);
    Q_INVOKABLE void quit();

signals:
    void tabsChanged();
    void platformsChanged();
    void currentTabChanged();
    void runningChanged();
    void scanningChanged();
    void autostartChanged();
    void notify(const QString& message);

private:
    void reloadGames();
    void rebuildTabs();
    void setRunning(bool running);
    void setScanning(bool scanning);
    static QString coversDir();

    Config m_config;
    Database m_db;
    Launcher m_launcher;
    GamepadManager m_gamepad;
    GameListModel m_games;
    HardwareInfo m_hw;
    QFutureWatcher<QList<ScanResult>> m_scanWatcher;
    QVariantList m_tabs;
    QString m_currentTab = "all";
    bool m_running = false;
    bool m_scanning = false;
    bool m_autostart = false;
    bool m_windowed = false;
};

}  // namespace orbit
