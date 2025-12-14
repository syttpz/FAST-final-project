#include "MemoryMonitor.h"
#include <windows.h>

std::string MemoryMonitor::name() const {
    return "memory";
}
// collect memory usage statistics
nlohmann::json MemoryMonitor::collect() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo); // must be set before calling GlobalMemoryStatusEx

    if (!GlobalMemoryStatusEx(&memInfo)) { 
        return { {"error", "failed to query memory"} };
    }

    // MB
    uint64_t totalMB = memInfo.ullTotalPhys / (1024 * 1024);
    uint64_t availMB = memInfo.ullAvailPhys / (1024 * 1024);
    uint64_t usedMB  = totalMB - availMB;

    return {
        {"total_mb", totalMB},
        {"used_mb", usedMB},
        {"usage_percent", memInfo.dwMemoryLoad}
    };
}
