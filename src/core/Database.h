#pragma once

#include "core/Models.h"

namespace orbit {

// SQLite storage for the game library. Must be used from the thread that created it.
class Database {
public:
    explicit Database(QString connectionName = "orbit");
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool open(const QString& filePath);

    QList<Game> games() const;
    std::optional<Game> game(qint64 id) const;

    // Inserts new games, refreshes cover/platform of known ones (keeping playtime and
    // favorites) and removes games of this platform that are no longer present.
    void syncPlatform(const QString& platformId, const QList<Game>& found);

    void setFavorite(qint64 id, bool favorite);
    void addPlaytime(qint64 id, qint64 seconds);

private:
    QString m_connection;
};

}  // namespace orbit
