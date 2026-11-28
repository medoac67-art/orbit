#include "core/Config.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

namespace orbit {

namespace {
QStringList toList(const QJsonValue& v) {
    QStringList out;
    for (const auto& item : v.toArray()) out << item.toString();
    return out;
}
}  // namespace

QString Config::userConfigPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) +
           "/emulators.json";
}

QList<Platform> Config::parse(const QByteArray& json, QString* error) {
    QJsonParseError pe;
    const auto doc = QJsonDocument::fromJson(json, &pe);
    if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
        if (error) *error = pe.errorString();
        return {};
    }
    QList<Platform> out;
    for (const auto& v : doc.object().value("platforms").toArray()) {
        const auto o = v.toObject();
        Platform p;
        p.id = o.value("id").toString();
        p.name = o.value("name").toString(p.id);
        for (const auto& e : toList(o.value("extensions"))) p.extensions << e.toLower();
        p.romDir = o.value("romDir").toString();
        const auto emu = o.value("emulator").toObject();
        p.emulator.path = emu.value("path").toString();
        p.emulator.args = toList(emu.value("args"));
        const auto presets = emu.value("presets").toObject();
        for (auto it = presets.begin(); it != presets.end(); ++it)
            p.emulator.presets.insert(it.key(), toList(it.value()));
        if (!p.id.isEmpty()) out.push_back(p);
    }
    return out;
}

QByteArray Config::serialize(const QList<Platform>& platforms) {
    QJsonArray arr;
    for (const auto& p : platforms) {
        QJsonObject presets;
        for (auto it = p.emulator.presets.cbegin(); it != p.emulator.presets.cend(); ++it)
            presets.insert(it.key(), QJsonArray::fromStringList(it.value()));
        QJsonObject emu;
        emu.insert("path", p.emulator.path);
        emu.insert("args", QJsonArray::fromStringList(p.emulator.args));
        emu.insert("presets", presets);
        QJsonObject o;
        o.insert("id", p.id);
        o.insert("name", p.name);
        o.insert("extensions", QJsonArray::fromStringList(p.extensions));
        o.insert("romDir", p.romDir);
        o.insert("emulator", emu);
        arr.append(o);
    }
    QJsonObject root;
    root.insert("version", 1);
    root.insert("platforms", arr);
    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

bool Config::load() {
    QByteArray data;
    QFile user(userConfigPath());
    if (user.open(QIODevice::ReadOnly)) {
        data = user.readAll();
    } else {
        QFile bundled(":/config/emulators.json");
        if (!bundled.open(QIODevice::ReadOnly)) return false;
        data = bundled.readAll();
    }
    auto parsed = parse(data);
    if (parsed.isEmpty()) return false;
    m_platforms = std::move(parsed);
    return true;
}

bool Config::save() const {
    QDir().mkpath(QFileInfo(userConfigPath()).absolutePath());
    QSaveFile f(userConfigPath());
    if (!f.open(QIODevice::WriteOnly)) return false;
    f.write(serialize(m_platforms));
    return f.commit();
}

Platform* Config::find(const QString& id) {
    for (auto& p : m_platforms)
        if (p.id == id) return &p;
    return nullptr;
}

const Platform* Config::find(const QString& id) const {
    for (const auto& p : m_platforms)
        if (p.id == id) return &p;
    return nullptr;
}

}  // namespace orbit
