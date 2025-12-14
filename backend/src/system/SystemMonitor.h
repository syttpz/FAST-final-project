#ifndef SYSTEM_MONITOR_H
#define SYSTEM_MONITOR_H


#include <string>
#include "third_party/json.hpp"


// base class
class SystemMonitor { 
public:

    virtual ~SystemMonitor() = default;

    virtual std::string name() const = 0;

    virtual nlohmann::json collect() = 0;
};

#endif