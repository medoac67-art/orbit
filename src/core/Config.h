#pragma once

#include "core/Models.h"

namespace orbit {

// Stores the platform/emulator configuration as JSON in the user's config directory.
// On first run the bundled default (:/config/emulators.json) is used.
class Config {
public:
    static QString userConfigPath();
    static QList<Platform> parse(const QByteArray& json, QString* error = nullptr);
    static QByteArray serialize(const QList<Platform>& platforms);

    bool load();
    bool save() const;

    const QList<Platform>& platforms() const { return m_platforms; }
    Platform* find(const QString& id);
    const Platform* find(const QString& id) const;

private:
    QList<Platform> m_platforms;
};

}  // namespace orbit
