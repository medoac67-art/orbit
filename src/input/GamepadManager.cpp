#include "input/GamepadManager.h"

#define SDL_MAIN_HANDLED
#include <SDL.h>

#include <QDebug>
#include <algorithm>
#include <cstdlib>

namespace orbit {

namespace {
constexpr int kUp = 1, kDown = 2, kLeft = 3, kRight = 4;
constexpr int kDeadzone = 16000;
}  // namespace

GamepadManager::GamepadManager(QObject* parent) : QObject(parent) {
    m_timer.setInterval(16);
    m_timer.setTimerType(Qt::PreciseTimer);
    connect(&m_timer, &QTimer::timeout, this, &GamepadManager::poll);
}

GamepadManager::~GamepadManager() {
    m_timer.stop();
    for (auto* c : std::as_const(m_controllers))
        SDL_GameControllerClose(static_cast<SDL_GameController*>(c));
    m_controllers.clear();
    if (m_sdlReady) SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS);
}

bool GamepadManager::initialize() {
    if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
        qWarning() << "SDL init failed:" << SDL_GetError();
        return false;
    }
    m_sdlReady = true;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) openController(i);
    m_repeat.start();
    m_timer.start();
    return true;
}

void GamepadManager::setActive(bool active) {
    if (m_active == active) return;
    m_active = active;
    for (auto& d : m_dpad) d = false;
    m_stickDir = 0;
    m_dir = 0;
}

void GamepadManager::openController(int deviceIndex) {
    if (!SDL_IsGameController(deviceIndex)) return;
    SDL_GameController* c = SDL_GameControllerOpen(deviceIndex);
    if (!c) return;
    const int id = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(c));
    if (m_controllers.contains(id)) {
        SDL_GameControllerClose(c);  // opened twice (initial scan + added event)
        return;
    }
    m_controllers.insert(id, c);
    emit connectedChanged();
}

void GamepadManager::closeController(int instanceId) {
    if (void* c = m_controllers.take(instanceId)) {
        SDL_GameControllerClose(static_cast<SDL_GameController*>(c));
        emit connectedChanged();
    }
}

void GamepadManager::poll() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_CONTROLLERDEVICEADDED: openController(e.cdevice.which); break;
        case SDL_CONTROLLERDEVICEREMOVED: closeController(e.cdevice.which); break;
        case SDL_CONTROLLERBUTTONDOWN:
            if (m_active) onButton(e.cbutton.button, true);
            break;
        case SDL_CONTROLLERBUTTONUP:
            if (m_active) onButton(e.cbutton.button, false);
            break;
        case SDL_CONTROLLERAXISMOTION:
            if (m_active) onAxis(e.caxis.axis, e.caxis.value);
            break;
        default: break;
        }
    }
    if (m_active && m_dir != 0 && m_repeat.elapsed() >= m_repeatDelay) {
        emit navigate(m_dir);
        m_repeat.restart();
        m_repeatDelay = 110;
    }
}

void GamepadManager::onButton(int button, bool down) {
    switch (button) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP: m_dpad[kUp] = down; updateDirection(); return;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: m_dpad[kDown] = down; updateDirection(); return;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: m_dpad[kLeft] = down; updateDirection(); return;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: m_dpad[kRight] = down; updateDirection(); return;
    default: break;
    }
    if (!down) return;
    switch (button) {
    case SDL_CONTROLLER_BUTTON_A: emit accept(); break;
    case SDL_CONTROLLER_BUTTON_B: emit back(); break;
    case SDL_CONTROLLER_BUTTON_X: emit secondary(); break;
    case SDL_CONTROLLER_BUTTON_Y: emit favorite(); break;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: emit tabPrevious(); break;
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: emit tabNext(); break;
    case SDL_CONTROLLER_BUTTON_START:
    case SDL_CONTROLLER_BUTTON_GUIDE: emit menu(); break;
    default: break;
    }
}

void GamepadManager::onAxis(int axis, int value) {
    if (axis != SDL_CONTROLLER_AXIS_LEFTX && axis != SDL_CONTROLLER_AXIS_LEFTY) return;
    static int x = 0, y = 0;
    (axis == SDL_CONTROLLER_AXIS_LEFTX ? x : y) = value;
    const int ax = std::abs(x), ay = std::abs(y);
    if (std::max(ax, ay) < kDeadzone) m_stickDir = 0;
    else if (ax > ay) m_stickDir = x < 0 ? kLeft : kRight;
    else m_stickDir = y < 0 ? kUp : kDown;
    updateDirection();
}

void GamepadManager::updateDirection() {
    int dir = 0;
    for (int d = kUp; d <= kRight && dir == 0; ++d)
        if (m_dpad[d]) dir = d;
    if (dir == 0) dir = m_stickDir;
    if (dir == m_dir) return;
    m_dir = dir;
    if (dir != 0) {
        emit navigate(dir);
        m_repeat.restart();
        m_repeatDelay = 350;
    }
}

}  // namespace orbit
