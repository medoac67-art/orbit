#include "models/GameListModel.h"

#include <QUrl>
#include <algorithm>

namespace orbit {

namespace {
QString playtimeText(qint64 s) {
    if (s <= 0) return QObject::tr("Never played");
    if (s < 60) return QObject::tr("< 1 min");
    const qint64 m = s / 60;
    if (m < 60) return QObject::tr("%1 min").arg(m);
    return QObject::tr("%1 h %2 min").arg(m / 60).arg(m % 60);
}
}  // namespace

GameListModel::GameListModel(QObject* parent) : QAbstractListModel(parent) {}

int GameListModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : count();
}

QHash<int, QByteArray> GameListModel::roleNames() const {
    return {{GameIdRole, "gameId"},
            {TitleRole, "title"},
            {PlatformIdRole, "platformId"},
            {PlatformNameRole, "platformName"},
            {PathRole, "path"},
            {CoverUrlRole, "coverUrl"},
            {FavoriteRole, "favorite"},
            {PlaytimeTextRole, "playtimeText"},
            {LastPlayedTextRole, "lastPlayedText"}};
}

QVariant GameListModel::roleValue(const Game& g, int role) const {
    switch (role) {
    case GameIdRole: return g.id;
    case TitleRole: return g.title;
    case PlatformIdRole: return g.platformId;
    case PlatformNameRole: return m_platformNames.value(g.platformId, g.platformId);
    case PathRole: return g.path;
    case CoverUrlRole:
        return g.cover.isEmpty() ? QString() : QUrl::fromLocalFile(g.cover).toString();
    case FavoriteRole: return g.favorite;
    case PlaytimeTextRole: return playtimeText(g.playSeconds);
    case LastPlayedTextRole:
        return g.lastPlayed.isValid() ? g.lastPlayed.toString("yyyy-MM-dd") : QStringLiteral("-");
    default: return {};
    }
}

QVariant GameListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= count()) return {};
    return roleValue(m_view.at(index.row()), role);
}

QVariantMap GameListModel::get(int row) const {
    QVariantMap map;
    if (row < 0 || row >= count()) return map;
    const auto names = roleNames();
    for (auto it = names.cbegin(); it != names.cend(); ++it)
        map.insert(QString::fromUtf8(it.value()), roleValue(m_view.at(row), it.key()));
    return map;
}

std::optional<Game> GameListModel::gameAt(int row) const {
    if (row < 0 || row >= count()) return std::nullopt;
    return m_view.at(row);
}

void GameListModel::setGames(QList<Game> games) {
    m_all = std::move(games);
    applyFilter();
}

void GameListModel::setPlatformNames(QHash<QString, QString> names) {
    m_platformNames = std::move(names);
}

void GameListModel::setFilter(const QString& filter) {
    if (filter == m_filter) return;
    m_filter = filter;
    applyFilter();
}

bool GameListModel::matches(const Game& g) const {
    if (m_filter == "all") return true;
    if (m_filter == "favorites") return g.favorite;
    if (m_filter == "recent") return g.lastPlayed.isValid();
    return g.platformId == m_filter;
}

void GameListModel::applyFilter() {
    beginResetModel();
    m_view.clear();
    for (const auto& g : m_all)
        if (matches(g)) m_view.push_back(g);
    if (m_filter == "recent") {
        std::sort(m_view.begin(), m_view.end(),
                  [](const Game& a, const Game& b) { return a.lastPlayed > b.lastPlayed; });
        if (m_view.size() > 30) m_view.resize(30);
    }
    endResetModel();
    emit countChanged();
}

void GameListModel::updateGame(const Game& g) {
    for (auto& a : m_all)
        if (a.id == g.id) {
            a = g;
            break;
        }
    for (int i = 0; i < count(); ++i) {
        if (m_view[i].id != g.id) continue;
        if (matches(g)) {
            m_view[i] = g;
            emit dataChanged(index(i), index(i));
        } else {
            beginRemoveRows({}, i, i);
            m_view.removeAt(i);
            endRemoveRows();
            emit countChanged();
        }
        return;
    }
}

}  // namespace orbit
