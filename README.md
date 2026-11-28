# Orbit

واجهة (Frontend) بأسلوب Gaming Mode / Steam Deck لتشغيل المحاكيات على ويندوز، مكتوبة بـ **C++20 + Qt 6/QML**،
ومصممة لتكون خفيفة على الأجهزة الضعيفة. Orbit **لا يحتوي على محاكي**: هو يدير مكتبة ألعابك ويشغّل المحاكيات
الموجودة (DuckStation, PCSX2, xemu, Xenia, RPCS3) ويتحكم فيها بالجويستيك.

A fullscreen, controller-driven launcher for emulators on Windows 10/11. It does not bundle any emulator,
BIOS, firmware or game: you provide your own legally obtained files.

## Features (v0.1)
- Fullscreen horizontal game shelf, full controller navigation (SDL2) + keyboard
- Library scanner (recursive, background thread) stored in SQLite
- Tabs: Recent / Favorites / All / per platform
- Launches emulators via command line, tracks play time, returns to Orbit when the game closes
- UI is hidden while a game runs (no resources used by the frontend)
- Hardware detection (CPU/RAM/GPU) -> `low | mid | high` profile; animations auto-disabled on `low`
- Per-platform preset arguments (`presets` in `emulators.json`), added before the normal arguments
- Optional autostart with Windows (console mode)
- Local covers: put `Game Name.png|jpg` next to the game file, or in `%APPDATA%/Orbit/Orbit/covers/<platform>/`

## Controls
| Action | Gamepad | Keyboard |
|---|---|---|
| Move | D-Pad / Left stick | Arrow keys |
| Play / Select | A | Enter / Space |
| Back | B | Esc / Backspace |
| Emulator path (Settings) | X | X |
| Favorite | Y | F |
| Switch tab | LB / RB | Q / E |
| Menu | Start / Guide | Tab / M |

Run with `--windowed` for development.

## Build (Windows)
Requirements: Visual Studio 2022 (C++ workload), CMake 3.21+, Ninja, Qt 6.5+ (MSVC 64-bit kit), vcpkg.

```powershell
git clone https://github.com/microsoft/vcpkg C:\vcpkg; C:\vcpkg\bootstrap-vcpkg.bat
$env:VCPKG_ROOT = "C:\vcpkg"
$env:QT_ROOT_DIR = "C:\Qt\6.8.1\msvc2022_64"      # adjust to your Qt install
# run from "x64 Native Tools Command Prompt for VS 2022" (or call vcvars64.bat)
cmake --preset release
cmake --build --preset release
ctest --preset release
```
Package: copy `orbit.exe` + `SDL2.dll` to `dist\`, run `windeployqt --qmldir src\ui dist\orbit.exe`, then compile
`installer\orbit.iss` with Inno Setup.

## Configuration
`%LOCALAPPDATA%\Orbit\Orbit\emulators.json` (created from `config/emulators.json` on first change).
Set ROM folders and emulator executables from **Menu > Settings**. `{rom}` in `args` is replaced by the game path.
The default arguments are a starting point: **verify them against your emulator version**.

## Project layout
```
src/core      Config, Database (SQLite), Scanner, Launcher, Models
src/models    GameListModel (QAbstractListModel)
src/input     GamepadManager (SDL2)
src/platform  HardwareInfo (DXGI), ShellMode (autostart)
src/ui        QML (Main, LibraryPage, GameShelf, QuickMenu, SettingsPage, Theme)
tests         Qt Test unit tests
```

## Roadmap
- Cover download (SteamGridDB / ScreenScraper) with thumbnail cache
- Real auto-tuning: write per-emulator settings files from the hardware profile
- In-game overlay / quick menu (save state, exit) via global hotkey
- Multi-disc (m3u) handling, PS3 folder games, per-game settings
- Navigation sounds, themes, gamepad-friendly file picker

## Legal
Emulation is legal; distributing copyrighted BIOS/firmware/games is not. Orbit ships none of them.
Not affiliated with Valve, Sony, Microsoft or any emulator project. Qt is used under LGPLv3 (dynamic linking).
