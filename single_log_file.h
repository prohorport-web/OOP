#pragma once
#include <string>
#include "log_level.h"

class SingleLogFile {
public:
    std::string getFilePath(LogLevel level) const;
};