#pragma once
#include <map>
#include <string>
#include <vector>
#include "command_type.h"

class ControlsConfig {
public:
    ControlsConfig();

    void setDefaults();
    bool loadFromFile(const std::string& path, std::string& errorMessage);
    CommandType findCommand(char key) const;
    std::string describe() const;

private:
    std::map<CommandType, char> keyByCommand;

    std::vector<CommandType> getAllCommands() const;
    std::string getCommandName(CommandType command) const;
    bool parseCommandName(const std::string& name, CommandType& command) const;
    bool tryReadFile(const std::string& path, std::map<CommandType, char>& keys, std::string& errorMessage) const;
};