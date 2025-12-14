#include "MonitorManager.h"

void MonitorManager::registerMonitor(std::unique_ptr<SystemMonitor> monitor) {
    monitors.push_back(std::move(monitor));
}

nlohmann::json MonitorManager::collectAll() {
    nlohmann::json result;


    // collect data from all registered monitors
    for (const auto& m : monitors) {
        result[m->name()] = m->collect();
    }

    return result;
}
