#include "DiskMonitor.h"
#include <windows.h>

std::string DiskMonitor::name() const {
    return "disk";
}
// collect disk usage statistics for C:
nlohmann::json DiskMonitor::collect() {
    ULARGE_INTEGER totalBytes;
    ULARGE_INTEGER freeBytes;

    BOOL ok = GetDiskFreeSpaceExA(
        "C:\\",
        nullptr,
        &totalBytes,
        &freeBytes
    );

    // check for errors
    if (!ok) {
        return { {"error", "GetDiskFreeSpaceEx failed"} };
    }

    uint64_t totalGB = totalBytes.QuadPart / (1024ULL * 1024ULL * 1024ULL); // convert to GB
    uint64_t freeGB  = freeBytes.QuadPart  / (1024ULL * 1024ULL * 1024ULL);



    return {
        {"total_gb", totalGB},
        {"free_gb", freeGB}
    };
}
