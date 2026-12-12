#pragma once
#include <string>
#include "command_type.h"
#include "controls_config.h"

class Input {
public:
    explicit Input(const std::string& controlsFilePath);

    CommandType readCommand() const;
    bool isInputClosed() const;
    std::string getConfigNotice() const;
    std::string describeControls() const;

private:
    ControlsConfig controls;
    std::string configNotice;
};