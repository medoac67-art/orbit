#include <QtTest>

#include "core/Launcher.h"

using namespace orbit;

class TstLauncher : public QObject {
    Q_OBJECT
private slots:
    void presetsComeFirstAndRomIsSubstituted() {
        Platform p;
        p.emulator.args = {"-fullscreen", "--", "{rom}"};
        p.emulator.presets["low"] = {"-nogui"};
        const auto args = Launcher::buildArgs(p, "C:/Games/My Game.cue", "low");
        QCOMPARE(args, QStringList({"-nogui", "-fullscreen", "--", "C:/Games/My Game.cue"}));
    }
    void unknownTierAddsNothing() {
        Platform p;
        p.emulator.args = {"{rom}"};
        QCOMPARE(Launcher::buildArgs(p, "x.iso", "high"), QStringList({"x.iso"}));
    }
    void missingEmulatorIsReported() {
        Launcher l;
        Platform p;
        p.name = "PS1";
        Game g;
        QString err;
        QVERIFY(!l.launch(g, p, "low", &err));
        QVERIFY(!err.isEmpty());
    }
};

QTEST_GUILESS_MAIN(TstLauncher)
#include "tst_launcher.moc"
