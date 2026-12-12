#pragma once
#include "logger_interface.h"

class ZeroLogger : public InterfaceLogger {
public:
    void log(LogLevel level, const std::string& message) override;
};
