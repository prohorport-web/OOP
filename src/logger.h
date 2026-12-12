#pragma once
#include <fstream>
#include <string>
#include "log_settings.h"
#include "logger_interface.h"

template <typename LogFiles>
class Logger : public InterfaceLogger {
public:
    explicit Logger(const LogSettings& logSettings) : settings(logSettings), entriesCount(0) {}

    void log(LogLevel level, const std::string& message) override {
        if (settings.isEnabled(level) == false) {
            return;
        }

        std::ofstream file(files.getFilePath(level), std::ios::app);
        if (file.is_open() == false) {
            return;
        }
        entriesCount = entriesCount + 1;
        file << "#" << entriesCount << " [" << settings.getLevelName(level) << "] " << message << "\n";
    }

private:
    LogSettings settings;
    LogFiles files;
    int entriesCount;
};