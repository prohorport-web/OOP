#pragma once
#include <memory>
#include <string>
#include <vector>
#include "field_text_reader.h"
#include "game_rules.h"
#include "robot.h"
#include "text_line.h"

class GameLoader {
public:
    std::unique_ptr<GameRules> load(const std::string& path, std::string& errorMessage) const;

private:
    struct LoadedData {
        int levelNumber = 0;
        int turnCounter = -1;
        bool isEnded = false;
        FieldTextReader fieldReader;
        std::unique_ptr<Robot> player;
        std::unique_ptr<Robot> ally;
        std::vector<Robot> enemies;
        Robot* currentRobot = nullptr;
    };

    void readLine(TextLine& line, LoadedData& data) const;
    void readRobot(TextLine& line, LoadedData& data) const;
    void readSkill(TextLine& line, LoadedData& data) const;
};