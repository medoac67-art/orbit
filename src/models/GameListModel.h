#pragma once

#include <QAbstractListModel>
#include <QHash>
#include <QVariantMap>

#include "core/Models.h"

namespace orbit {

// List model for QML. Filters: "all", "favorites", "recent" or a platform id.
class GameListModel : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)
public:
    enum Roles {
        GameIdRole = Qt::UserRole + 1,
        TitleRole,
        PlatformIdRole,
        PlatformNameRole,
        PathRole,
        CoverUrlRole,
        FavoriteRole,
        PlaytimeTextRole,
        LastPlayedTextRole
    };

    explicit GameListModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const { return static_cast<int>(m_view.size()); }
    void setGames(QList<Game> games);
    void setPlatformNames(QHash<QString, QString> names);
    void setFilter(const QString& filter);
    const QString& filter() const { return m_filter; }
    std::optional<Game> gameAt(int row) const;
    void updateGame(const Game& game);

    Q_INVOKABLE QVariantMap get(int row) const;

signals:
    void countChanged();

private:
    bool matches(const Game& g) const;
    void applyFilter();
    QVariant roleValue(const Game& g, int role) const;

    QList<Game> m_all;
    QList<Game> m_view;
    QHash<QString, QString> m_platformNames;
    QString m_filter = "all";
};

}  // namespace orbit
