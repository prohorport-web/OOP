#pragma once
#include <string>
#include "log_level.h"

class SeparateLogFiles {
public:
    std::string getFilePath(LogLevel level) const;
};