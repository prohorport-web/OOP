#include "separate_log_files.h"

std::string SeparateLogFiles::getFilePath(LogLevel level) const {
    bool isError = level == LogLevel::ProgramError || level == LogLevel::GameError;
    return isError ? "errors.log" : "info.log";
}