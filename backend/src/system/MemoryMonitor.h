#pragma once
#include "SystemMonitor.h"

class MemoryMonitor : public SystemMonitor {
public:
    std::string name() const override;
    nlohmann::json collect() override;
};
