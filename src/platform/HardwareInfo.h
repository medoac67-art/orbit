#pragma once

#include <QString>

namespace orbit {

struct HardwareInfo {
    QString cpuName;
    QString gpuName;
    int cpuThreads = 0;
    quint64 ramBytes = 0;

    static HardwareInfo detect();

    // "low" | "mid" | "high". Conservative on purpose: weak machines get lighter settings.
    QString tier() const;
    QString summary() const;
};

}  // namespace orbit
