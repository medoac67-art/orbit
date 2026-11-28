#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QProcess>

#include "core/Models.h"

namespace orbit {

// Starts an emulator for a game and tracks how long it ran.
class Launcher : public QObject {
    Q_OBJECT
public:
    explicit Launcher(QObject* parent = nullptr);

    bool isRunning() const { return m_process.state() != QProcess::NotRunning; }

    // tier: "low" | "mid" | "high" (selects extra arguments from the emulator presets)
    bool launch(const Game& game, const Platform& platform, const QString& tier,
                QString* error = nullptr);
    void stop();

    // preset args first, then the configured args; "{rom}" is substituted everywhere.
    static QStringList buildArgs(const Platform& platform, const QString& romPath,
                                 const QString& tier);

signals:
    void started(qint64 gameId);
    void finished(qint64 gameId, qint64 seconds, int exitCode);
    void failed(const QString& message);

private:
    QProcess m_process;
    QElapsedTimer m_timer;
    qint64 m_gameId = 0;
};

}  // namespace orbit
