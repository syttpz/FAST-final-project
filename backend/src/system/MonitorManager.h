#pragma once
#include <vector>
#include <memory>
#include "third_party/json.hpp"
#include "SystemMonitor.h"


// manages all system monitors
class MonitorManager { 
public:
    void registerMonitor(std::unique_ptr<SystemMonitor> monitor);
    nlohmann::json collectAll();

private:
    std::vector<std::unique_ptr<SystemMonitor>> monitors;
};
