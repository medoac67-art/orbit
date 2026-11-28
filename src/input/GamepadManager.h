#pragma once

#include <QElapsedTimer>
#include <QHash>
#include <QObject>
#include <QTimer>

namespace orbit {

// Polls SDL2's GameController API and turns it into UI navigation signals.
// navigate(dir): 1 = up, 2 = down, 3 = left, 4 = right (auto-repeats while held).
class GamepadManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
public:
    explicit GamepadManager(QObject* parent = nullptr);
    ~GamepadManager() override;

    bool initialize();
    bool connected() const { return !m_controllers.isEmpty(); }

    // While inactive (a game is running) events are drained and ignored.
    void setActive(bool active);

signals:
    void navigate(int direction);
    void accept();     // A
    void back();       // B
    void secondary();  // X
    void favorite();   // Y
    void tabPrevious();  // LB
    void tabNext();      // RB
    void menu();         // Start / Guide
    void connectedChanged();

private:
    void poll();
    void openController(int deviceIndex);
    void closeController(int instanceId);
    void onButton(int button, bool down);
    void onAxis(int axis, int value);
    void updateDirection();

    QTimer m_timer;
    QElapsedTimer m_repeat;
    QHash<int, void*> m_controllers;  // SDL instance id -> SDL_GameController*
    bool m_sdlReady = false;
    bool m_active = true;
    bool m_dpad[5] = {false, false, false, false, false};  // index = direction (1..4)
    int m_stickDir = 0;
    int m_dir = 0;
    int m_repeatDelay = 350;
};

}  // namespace orbit
