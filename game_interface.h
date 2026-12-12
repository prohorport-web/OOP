#pragma once
#include <memory>
#include <string>
#include "command_type.h"
#include "logger_interface.h"
#include "game_session.h"
#include "game_rules.h"

class InterfaceGame {
public:
    virtual ~InterfaceGame() = default;
    virtual void startNewGame() = 0;
    virtual void execute(CommandType command) = 0;
    virtual bool loadRules(std::unique_ptr<GameRules> loadedRules, std::string& errorMessage) = 0;
    virtual const GameSession& getSession() const = 0;
    virtual bool isFinished() const = 0;
    virtual InterfaceLogger& getLogger() = 0;
};