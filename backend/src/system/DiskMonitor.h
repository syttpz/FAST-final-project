#pragma once
#include "SystemMonitor.h"

class DiskMonitor : public SystemMonitor {
public:
    std::string name() const override;
    nlohmann::json collect() override;
};
