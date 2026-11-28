#include "core/Launcher.h"

#include <QFileInfo>
#include <QTimer>

namespace orbit {

Launcher::Launcher(QObject* parent) : QObject(parent) {
    connect(&m_process, &QProcess::started, this, [this] {
        m_timer.start();
        emit started(m_gameId);
    });
    connect(&m_process, &QProcess::finished, this, [this](int code, QProcess::ExitStatus) {
        const qint64 id = m_gameId;
        m_gameId = 0;
        emit finished(id, m_timer.isValid() ? m_timer.elapsed() / 1000 : 0, code);
    });
    connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError e) {
        if (e == QProcess::FailedToStart) {
            m_gameId = 0;
            emit failed(tr("Could not start the emulator: %1").arg(m_process.errorString()));
        }
    });
}

QStringList Launcher::buildArgs(const Platform& platform, const QString& romPath,
                                const QString& tier) {
    QStringList all = platform.emulator.presets.value(tier);
    all += platform.emulator.args;
    for (auto& a : all) a.replace("{rom}", romPath);
    return all;
}

bool Launcher::launch(const Game& game, const Platform& platform, const QString& tier,
                      QString* error) {
    auto fail = [&](const QString& msg) {
        if (error) *error = msg;
        return false;
    };
    if (isRunning()) return fail(tr("A game is already running"));
    if (platform.emulator.path.isEmpty())
        return fail(tr("No emulator set for %1 (Menu > Settings)").arg(platform.name));
    const QFileInfo exe(platform.emulator.path);
    if (!exe.exists()) return fail(tr("Emulator not found: %1").arg(platform.emulator.path));
    if (!QFileInfo::exists(game.path)) return fail(tr("Game file not found: %1").arg(game.path));

    m_gameId = game.id;
    m_process.setProgram(exe.absoluteFilePath());
    m_process.setArguments(buildArgs(platform, game.path, tier));
    m_process.setWorkingDirectory(exe.absolutePath());
    m_process.start();
    return true;
}

void Launcher::stop() {
    if (!isRunning()) return;
    m_process.terminate();
    QTimer::singleShot(3000, &m_process, [this] {
        if (m_process.state() != QProcess::NotRunning) m_process.kill();
    });
}

}  // namespace orbit
