#include "log_settings.h"
#include <fstream>
#include <sstream>

LogSettings::LogSettings() {
    enableAllLevels();
}

void LogSettings::enableAllLevels() {
    for (LogLevel level : getAllLevels()) {
        enabledLevels[level] = true;
    }
}

std::vector<LogLevel> LogSettings::getAllLevels() const {
    return { LogLevel::ProgramInfo, LogLevel::GameInfo, LogLevel::ProgramError, LogLevel::GameError };
}

std::string LogSettings::getLevelName(LogLevel level) const {
    switch (level) {
    case LogLevel::ProgramInfo: return "ProgramInfo";
    case LogLevel::GameInfo: return "GameInfo";
    case LogLevel::ProgramError: return "ProgramError";
    case LogLevel::GameError: return "GameError";
    }
    return "";
}

bool LogSettings::parseLevelName(const std::string& name, LogLevel& level) const {
    for (LogLevel candidate : getAllLevels()) {
        if (getLevelName(candidate) == name) {
            level = candidate;
            return true;
        }
    }
    return false;
}

bool LogSettings::isEnabled(LogLevel level) const {
    return enabledLevels.at(level);
}

void LogSettings::setEnabled(LogLevel level, bool isEnabled) {
    enabledLevels[level] = isEnabled;
}

bool LogSettings::loadFromFile(const std::string& path, std::string& errorMessage) {
    std::ifstream file(path);
    if (file.is_open() == false) {
        errorMessage = "log settings file not found: " + path;
        enableAllLevels();
        return false;
    }

    std::map<LogLevel, bool> loaded;
    for (LogLevel level : getAllLevels()) {
        loaded[level] = false;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string levelName;
        std::string value;
        if (!(stream >> levelName)) {
            continue;
        }

        LogLevel level;
        if (parseLevelName(levelName, level) == false) {
            errorMessage = "unknown log level: " + levelName;
            enableAllLevels();
            return false;
        }
        if (!(stream >> value) || (value != "on" && value != "off")) {
            errorMessage = "log level " + levelName + " must be 'on' or 'off'";
            enableAllLevels();
            return false;
        }
        loaded[level] = value == "on";
    }
    enabledLevels = loaded;
    return true;
}