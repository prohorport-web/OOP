#include "controls_config.h"
#include <cctype>
#include <fstream>
#include <sstream>

ControlsConfig::ControlsConfig() {
    setDefaults();
}

std::vector<CommandType> ControlsConfig::getAllCommands() const {
    return { CommandType::MoveUp, CommandType::MoveDown, CommandType::MoveLeft, CommandType::MoveRight,
        CommandType::Confirm, CommandType::Cancel, CommandType::UseSkill, CommandType::Save,
        CommandType::Load, CommandType::OpenMenu, CommandType::SwitchView };
}

std::string ControlsConfig::getCommandName(CommandType command) const {
    switch (command) {
    case CommandType::MoveUp: return "MoveUp";
    case CommandType::MoveDown: return "MoveDown";
    case CommandType::MoveLeft: return "MoveLeft";
    case CommandType::MoveRight: return "MoveRight";
    case CommandType::Confirm: return "Confirm";
    case CommandType::Cancel: return "Cancel";
    case CommandType::UseSkill: return "UseSkill";
    case CommandType::Save: return "Save";
    case CommandType::Load: return "Load";
    case CommandType::OpenMenu: return "OpenMenu";
    case CommandType::SwitchView: return "SwitchView";
    default: return "Unknown";
    }
}

bool ControlsConfig::parseCommandName(const std::string& name, CommandType& command) const {
    for (CommandType candidate : getAllCommands()) {
        if (getCommandName(candidate) == name) {
            command = candidate;
            return true;
        }
    }
    return false;
}

void ControlsConfig::setDefaults() {
    keyByCommand = {
        { CommandType::MoveUp, 'w' }, { CommandType::MoveDown, 's' },
        { CommandType::MoveLeft, 'a' }, { CommandType::MoveRight, 'd' },
        { CommandType::Confirm, 'e' }, { CommandType::Cancel, 'c' },
        { CommandType::UseSkill, 'f' }, { CommandType::Save, 'p' },
        { CommandType::Load, 'l' }, { CommandType::OpenMenu, 'm' },
        { CommandType::SwitchView, 'v' }
    };
}

bool ControlsConfig::tryReadFile(const std::string& path, std::map<CommandType, char>& keys, std::string& errorMessage) const {
    std::ifstream file(path);
    if (file.is_open() == false) {
        errorMessage = "controls file not found: " + path;
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string commandName;
        std::string keyText;
        if (!(stream >> commandName)) {
            continue;
        }

        CommandType command;
        if (parseCommandName(commandName, command) == false) {
            errorMessage = "unknown command: " + commandName;
            return false;
        }
        if (!(stream >> keyText) || keyText.length() != 1) {
            errorMessage = "command " + commandName + " needs exactly one key";
            return false;
        }
        if (keys.count(command) > 0) {
            errorMessage = "command " + commandName + " has several keys";
            return false;
        }

        char key = static_cast<char>(std::tolower(static_cast<unsigned char>(keyText[0])));
        for (const auto& pair : keys) {
            if (pair.second == key) {
                errorMessage = std::string("key '") + key + "' is used for several commands";
                return false;
            }
        }
        keys[command] = key;
    }

    for (CommandType command : getAllCommands()) {
        if (keys.count(command) == 0) {
            errorMessage = "no key for command " + getCommandName(command);
            return false;
        }
    }
    return true;
}

bool ControlsConfig::loadFromFile(const std::string& path, std::string& errorMessage) {
    std::map<CommandType, char> keys;
    if (tryReadFile(path, keys, errorMessage) == false) {
        setDefaults();
        return false;
    }
    keyByCommand = keys;
    return true;
}

CommandType ControlsConfig::findCommand(char key) const {
    char lowerKey = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    for (const auto& pair : keyByCommand) {
        if (pair.second == lowerKey) {
            return pair.first;
        }
    }
    return CommandType::Unknown;
}

std::string ControlsConfig::describe() const {
    std::string text;
    for (CommandType command : getAllCommands()) {
        text = text + (text.empty() ? "" : " | ") + getCommandName(command) + "=" + keyByCommand.at(command);
    }
    return text;
}