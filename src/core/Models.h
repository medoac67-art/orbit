#pragma once

#include <QDateTime>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>
#include <optional>

namespace orbit {

struct Emulator {
    QString path;                        // full path to the emulator executable
    QStringList args;                    // command line, "{rom}" is replaced by the game path
    QMap<QString, QStringList> presets;  // "low" | "mid" | "high": extra args placed BEFORE args
};

struct Platform {
    QString id;
    QString name;
    QStringList extensions;  // lowercase, without the dot
    QString romDir;
    Emulator emulator;
};

struct Game {
    qint64 id = 0;
    QString platformId;
    QString title;
    QString path;
    QString cover;  // local image path or empty
    qint64 playSeconds = 0;
    QDateTime lastPlayed;
    bool favorite = false;
};

}  // namespace orbit
