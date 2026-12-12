#pragma once
#include <fstream>
#include <string>
#include "game_rules.h"

class GameSaver {
public:
    bool save(const GameRules& rules, const std::string& path, std::string& errorMessage) const;

private:
    void writeRobot(std::ofstream& file, const std::string& role, const Robot& robot) const;
};