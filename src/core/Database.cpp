#include "core/Database.h"

#include <QDir>
#include <QFileInfo>
#include <QSet>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

namespace orbit {

namespace {
constexpr auto kSelect =
    "SELECT id, platform, title, path, cover, play_seconds, last_played, favorite FROM games";

Game fromQuery(const QSqlQuery& q) {
    Game g;
    g.id = q.value(0).toLongLong();
    g.platformId = q.value(1).toString();
    g.title = q.value(2).toString();
    g.path = q.value(3).toString();
    g.cover = q.value(4).toString();
    g.playSeconds = q.value(5).toLongLong();
    const qint64 last = q.value(6).toLongLong();
    if (last > 0) g.lastPlayed = QDateTime::fromSecsSinceEpoch(last);
    g.favorite = q.value(7).toInt() != 0;
    return g;
}
}  // namespace

Database::Database(QString connectionName) : m_connection(std::move(connectionName)) {}

Database::~Database() {
    {
        auto db = QSqlDatabase::database(m_connection, false);
        if (db.isValid() && db.isOpen()) db.close();
    }
    QSqlDatabase::removeDatabase(m_connection);
}

bool Database::open(const QString& filePath) {
    QDir().mkpath(QFileInfo(filePath).absolutePath());
    auto db = QSqlDatabase::addDatabase("QSQLITE", m_connection);
    db.setDatabaseName(filePath);
    if (!db.open()) {
        qWarning() << "Database open failed:" << db.lastError().text();
        return false;
    }
    QSqlQuery q(db);
    q.exec("PRAGMA journal_mode=WAL");
    const bool ok = q.exec(
        "CREATE TABLE IF NOT EXISTS games("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " platform TEXT NOT NULL,"
        " title TEXT NOT NULL,"
        " path TEXT NOT NULL UNIQUE,"
        " cover TEXT NOT NULL DEFAULT '',"
        " play_seconds INTEGER NOT NULL DEFAULT 0,"
        " last_played INTEGER NOT NULL DEFAULT 0,"
        " favorite INTEGER NOT NULL DEFAULT 0)");
    if (!ok) qWarning() << "Schema failed:" << q.lastError().text();
    return ok;
}

QList<Game> Database::games() const {
    QList<Game> out;
    auto db = QSqlDatabase::database(m_connection);
    QSqlQuery q(db);
    if (!q.exec(QString(kSelect) + " ORDER BY title COLLATE NOCASE")) return out;
    while (q.next()) out.push_back(fromQuery(q));
    return out;
}

std::optional<Game> Database::game(qint64 id) const {
    auto db = QSqlDatabase::database(m_connection);
    QSqlQuery q(db);
    q.prepare(QString(kSelect) + " WHERE id = ?");
    q.addBindValue(id);
    if (q.exec() && q.next()) return fromQuery(q);
    return std::nullopt;
}

void Database::syncPlatform(const QString& platformId, const QList<Game>& found) {
    auto db = QSqlDatabase::database(m_connection);
    db.transaction();

    QSqlQuery ins(db);
    ins.prepare(
        "INSERT INTO games(platform, title, path, cover) VALUES(?, ?, ?, ?) "
        "ON CONFLICT(path) DO UPDATE SET platform = excluded.platform, cover = excluded.cover");
    QSet<QString> keep;
    for (const auto& g : found) {
        ins.addBindValue(platformId);
        ins.addBindValue(g.title);
        ins.addBindValue(g.path);
        ins.addBindValue(g.cover);
        ins.exec();
        keep.insert(g.path);
    }

    QList<qint64> stale;
    QSqlQuery sel(db);
    sel.prepare("SELECT id, path FROM games WHERE platform = ?");
    sel.addBindValue(platformId);
    if (sel.exec()) {
        while (sel.next())
            if (!keep.contains(sel.value(1).toString())) stale << sel.value(0).toLongLong();
    }
    QSqlQuery del(db);
    del.prepare("DELETE FROM games WHERE id = ?");
    for (qint64 id : stale) {
        del.addBindValue(id);
        del.exec();
    }
    db.commit();
}

void Database::setFavorite(qint64 id, bool favorite) {
    auto db = QSqlDatabase::database(m_connection);
    QSqlQuery q(db);
    q.prepare("UPDATE games SET favorite = ? WHERE id = ?");
    q.addBindValue(favorite ? 1 : 0);
    q.addBindValue(id);
    q.exec();
}

void Database::addPlaytime(qint64 id, qint64 seconds) {
    auto db = QSqlDatabase::database(m_connection);
    QSqlQuery q(db);
    q.prepare("UPDATE games SET play_seconds = play_seconds + ?, last_played = ? WHERE id = ?");
    q.addBindValue(seconds);
    q.addBindValue(QDateTime::currentSecsSinceEpoch());
    q.addBindValue(id);
    q.exec();
}

}  // namespace orbit
