#pragma once
#include <map>
#include <string>
#include <vector>
#include "log_level.h"

class LogSettings {
public:
    LogSettings();

    bool isEnabled(LogLevel level) const;
    void setEnabled(LogLevel level, bool isEnabled);
    std::string getLevelName(LogLevel level) const;
    bool loadFromFile(const std::string& path, std::string& errorMessage);

private:
    std::map<LogLevel, bool> enabledLevels;

    std::vector<LogLevel> getAllLevels() const;
    void enableAllLevels();
    bool parseLevelName(const std::string& name, LogLevel& level) const;
};