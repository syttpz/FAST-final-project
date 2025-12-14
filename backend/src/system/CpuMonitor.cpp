#include "CpuMonitor.h"


static uint64_t fileTimeToUint64(const FILETIME& ft) {
    return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

CpuMonitor::CpuMonitor() {
    GetSystemTimes(&prevIdle, &prevKernel, &prevUser); // initialize previous times
}

std::string CpuMonitor::name() const {
    return "cpu";
}



nlohmann::json CpuMonitor::collect() {
    FILETIME idle, kernel, user;
    GetSystemTimes(&idle, &kernel, &user); 


    // Calculate differences
    uint64_t idleDiff = fileTimeToUint64(idle) - fileTimeToUint64(prevIdle);
    uint64_t kernelDiff = fileTimeToUint64(kernel) - fileTimeToUint64(prevKernel);
    uint64_t userDiff = fileTimeToUint64(user) - fileTimeToUint64(prevUser);

    uint64_t total = kernelDiff + userDiff;
    double usage = 0.0;


    // avoid division err
    if (total > 0) {
        usage = (1.0 - (double)idleDiff / total) * 100.0;
    }

    // update prev times
    prevIdle = idle;
    prevKernel = kernel;
    prevUser = user;

    return {
        {"usage_percent", usage}
    };
}
