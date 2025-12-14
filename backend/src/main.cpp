#include <iostream>
#include <thread>
#include <chrono>

#include "system/MonitorManager.h"
#include "system/CpuMonitor.h"
#include "system/MemoryMonitor.h"
#include "system/DiskMonitor.h"

int main() {
    MonitorManager manager;

    manager.registerMonitor(std::make_unique<CpuMonitor>());
    manager.registerMonitor(std::make_unique<MemoryMonitor>());
    manager.registerMonitor(std::make_unique<DiskMonitor>());

    // 给 CPU 一个采样时间窗口
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    auto stats = manager.collectAll();
    std::cout << stats.dump(4) << std::endl;

    return 0;
}
