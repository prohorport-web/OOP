#pragma once
#include <string>
#include "log_level.h"

class InterfaceLogger {
public:
    virtual ~InterfaceLogger() = default;
    virtual void log(LogLevel level, const std::string& message) = 0;
};