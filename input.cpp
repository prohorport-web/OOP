#include "input.h"
#include <iostream>
#include <limits>

Input::Input(const std::string& controlsFilePath) {
    std::string errorMessage;
    if (controls.loadFromFile(controlsFilePath, errorMessage) == false) {
        configNotice = "Controls file is not used (" + errorMessage + "). Default controls are set.";
    }
}

CommandType Input::readCommand() const {
    std::cout << "> ";
    char key;
    if (!(std::cin >> key)) {
        return CommandType::Unknown;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return controls.findCommand(key);
}

bool Input::isInputClosed() const {
    return std::cin.eof();
}

std::string Input::getConfigNotice() const {
    return configNotice;
}

std::string Input::describeControls() const {
    return controls.describe();
}