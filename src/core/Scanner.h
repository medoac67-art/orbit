#pragma once

#include "core/Models.h"

namespace orbit::Scanner {

// Turns "Crash Bandicoot (USA) [SCUS-94900]" or "final_fantasy_x" into a display title.
QString titleFromFile(const QString& baseName);

// Recursively scans platform.romDir for files with the platform's extensions.
// Thread-safe (pure function), intended to run in a worker thread.
// Looks for a cover next to the game (same base name) or in coversDir/<platformId>/.
QList<Game> scanPlatform(const Platform& platform, const QString& coversDir);

}  // namespace orbit::Scanner
