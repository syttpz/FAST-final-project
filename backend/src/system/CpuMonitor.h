#pragma once
#include "SystemMonitor.h"
#include <windows.h>

class CpuMonitor : public SystemMonitor {
public:
    CpuMonitor();

    std::string name() const override;
    nlohmann::json collect() override;

private:
    FILETIME prevIdle, prevKernel, prevUser; // previous CPU times
};
