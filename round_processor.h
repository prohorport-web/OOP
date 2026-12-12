#pragma once
#include "game_rules.h"
#include "logger_interface.h"
#include "robot_ai.h"

class RoundProcessor {
public:
    void runBotsTurn(GameRules& rules, InterfaceLogger& logger) const;
    void finishRound(GameRules& rules) const;

private:
    RobotAi robotAi;

    void runBotTurn(Robot& bot, const std::vector<Robot*>& allRobots, Field& field, InterfaceLogger& logger) const;
};