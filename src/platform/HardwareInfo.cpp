#include "platform/HardwareInfo.h"

#include <QSettings>
#include <QThread>

#ifdef Q_OS_WIN
#include <windows.h>
#include <dxgi.h>
#endif

namespace orbit {

HardwareInfo HardwareInfo::detect() {
    HardwareInfo hw;
    hw.cpuThreads = QThread::idealThreadCount();
    hw.cpuName = "Unknown CPU";
    hw.gpuName = "Unknown GPU";
#ifdef Q_OS_WIN
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) hw.ramBytes = mem.ullTotalPhys;

    QSettings cpu("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
                  QSettings::NativeFormat);
    const QString name = cpu.value("ProcessorNameString").toString().trimmed();
    if (!name.isEmpty()) hw.cpuName = name;

    IDXGIFactory1* factory = nullptr;
    if (SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(&factory)))) {
        SIZE_T bestVram = 0;
        IDXGIAdapter1* adapter = nullptr;
        for (UINT i = 0; factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i) {
            DXGI_ADAPTER_DESC1 desc{};
            if (SUCCEEDED(adapter->GetDesc1(&desc)) && !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) &&
                (hw.gpuName == "Unknown GPU" || desc.DedicatedVideoMemory > bestVram)) {
                bestVram = desc.DedicatedVideoMemory;
                hw.gpuName = QString::fromWCharArray(desc.Description);
            }
            adapter->Release();
        }
        factory->Release();
    }
#endif
    return hw;
}

QString HardwareInfo::tier() const {
    constexpr quint64 GiB = 1024ull * 1024 * 1024;
    if (ramBytes == 0) return "mid";  // unknown
    if (ramBytes < 6 * GiB || cpuThreads <= 4) return "low";
    if (ramBytes < 12 * GiB || cpuThreads <= 6) return "mid";
    return "high";
}

QString HardwareInfo::summary() const {
    const double gib = static_cast<double>(ramBytes) / (1024.0 * 1024.0 * 1024.0);
    return QString("%1 (%2 threads) | %3 | %4 GB RAM | profile: %5")
        .arg(cpuName)
        .arg(cpuThreads)
        .arg(gpuName)
        .arg(gib, 0, 'f', 1)
        .arg(tier());
}

}  // namespace orbit
