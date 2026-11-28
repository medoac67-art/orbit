#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <QtTest>

#include "core/Scanner.h"

using namespace orbit;

class TstScanner : public QObject {
    Q_OBJECT
private slots:
    void titleFromFile_data() {
        QTest::addColumn<QString>("input");
        QTest::addColumn<QString>("expected");
        QTest::newRow("tags") << "Crash Bandicoot (USA) [SCUS-94900]" << "Crash Bandicoot";
        QTest::newRow("underscores") << "final_fantasy_x" << "final fantasy x";
        QTest::newRow("plain") << "Halo" << "Halo";
        QTest::newRow("only tag") << "(Unknown)" << "(Unknown)";
    }
    void titleFromFile() {
        QFETCH(QString, input);
        QFETCH(QString, expected);
        QCOMPARE(Scanner::titleFromFile(input), expected);
    }

    void scanFindsRoms() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QDir root(dir.path());
        QVERIFY(root.mkpath("sub"));
        for (const char* name : {"b game.cue", "sub/A Game (USA).CHD", "notes.txt"}) {
            QFile f(root.filePath(name));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("x");
        }
        Platform p;
        p.id = "ps1";
        p.extensions = {"cue", "chd"};
        p.romDir = dir.path();

        const auto games = Scanner::scanPlatform(p, dir.path() + "/covers");
        QCOMPARE(games.size(), 2);
        QCOMPARE(games[0].title, QString("A Game"));  // sorted by title
        QCOMPARE(games[1].title, QString("b game"));
        QCOMPARE(games[0].platformId, QString("ps1"));
    }
};

QTEST_GUILESS_MAIN(TstScanner)
#include "tst_scanner.moc"
