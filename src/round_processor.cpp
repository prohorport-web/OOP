#include "round_processor.h"

namespace {
    const int ENERGY_REGEN_PER_ROUND = 10;
    const int PLAYER_HEAL_PERIOD = 3;
    const int PLAYER_HEAL_AMOUNT = 10;
}

void RoundProcessor::runBotsTurn(GameRules& rules, InterfaceLogger& logger) const {
    std::vector<Robot*> allRobots = rules.getAllRobots();
    for (Robot& enemy : rules.getEnemies()) {
        runBotTurn(enemy, allRobots, rules.getField(), logger);
    }
    runBotTurn(rules.getAlly(), allRobots, rules.getField(), logger);
}

void RoundProcessor::runBotTurn(Robot& bot, const std::vector<Robot*>& allRobots, Field& field, InterfaceLogger& logger) const {
    if (bot.isAlive() == false) {
        return;
    }
    bot.startTurn();
    robotAi.takeTurn(bot, allRobots, field, logger);
    bot.endTurn();
}

void RoundProcessor::finishRound(GameRules& rules) const {
    for (Robot* robot : rules.getAllRobots()) {
        if (robot->isAlive()) {
            robot->healEnergy(ENERGY_REGEN_PER_ROUND);
        }
    }
    rules.increaseTurnCounter();
    if (rules.getTurnCounter() % PLAYER_HEAL_PERIOD == 0) {
        rules.getPlayer().heal(PLAYER_HEAL_AMOUNT);
    }
    rules.removeDeadEnemies();
}