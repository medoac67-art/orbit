#include "core/Scanner.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <algorithm>

namespace orbit::Scanner {

QString titleFromFile(const QString& baseName) {
    QString t = baseName;
    t.replace('_', ' ');
    static const QRegularExpression tags(R"(\s*[\(\[][^\)\]]*[\)\]])");
    t.remove(tags);
    static const QRegularExpression spaces(R"(\s{2,})");
    t.replace(spaces, " ");
    t = t.trimmed();
    return t.isEmpty() ? baseName : t;
}

namespace {
QString findCover(const QFileInfo& file, const QString& platformId, const QString& coversDir) {
    static const QStringList exts{"png", "jpg", "jpeg", "webp"};
    const QString base = file.completeBaseName();
    for (const auto& e : exts) {
        const QString beside = file.absolutePath() + "/" + base + "." + e;
        if (QFileInfo::exists(beside)) return beside;
    }
    for (const auto& e : exts) {
        const QString cached = coversDir + "/" + platformId + "/" + base + "." + e;
        if (QFileInfo::exists(cached)) return cached;
    }
    return {};
}
}  // namespace

QList<Game> scanPlatform(const Platform& platform, const QString& coversDir) {
    QList<Game> out;
    if (platform.romDir.isEmpty() || !QDir(platform.romDir).exists()) return out;

    const QSet<QString> wanted(platform.extensions.begin(), platform.extensions.end());
    QDirIterator it(platform.romDir, QDir::Files | QDir::Readable | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories | QDirIterator::FollowSymlinks);
    while (it.hasNext()) {
        it.next();
        const QFileInfo fi = it.fileInfo();
        if (!wanted.contains(fi.suffix().toLower())) continue;
        Game g;
        g.platformId = platform.id;
        g.path = fi.absoluteFilePath();
        g.title = titleFromFile(fi.completeBaseName());
        g.cover = findCover(fi, platform.id, coversDir);
        out.push_back(std::move(g));
    }
    std::sort(out.begin(), out.end(), [](const Game& a, const Game& b) {
        return a.title.compare(b.title, Qt::CaseInsensitive) < 0;
    });
    return out;
}

}  // namespace orbit::Scanner
