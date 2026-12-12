#pragma once
#include <vector>
#include "field.h"
#include "level.h"
#include "robot.h"

class GameRules {
public:
    explicit GameRules(Level&& firstLevel);
    GameRules(Field&& savedField, Robot&& savedPlayer, Robot&& savedAlly,
        std::vector<Robot>&& savedEnemies, int savedLevelNumber, int savedTurnCounter);

    Field& getField();
    const Field& getField() const;
    Robot& getPlayer();
    const Robot& getPlayer() const;
    Robot& getAlly();
    const Robot& getAlly() const;
    std::vector<Robot>& getEnemies();
    const std::vector<Robot>& getEnemies() const;
    int getLevelNumber() const;
    int getTurnCounter() const;

    void increaseTurnCounter();
    std::vector<Robot*> getAllRobots();
    bool areAllEnemiesDead() const;
    void removeDeadEnemies();
    void startNextLevel(Level&& nextLevel);

private:
    Field field;
    Robot player;
    Robot ally;
    std::vector<Robot> enemies;
    int levelNumber;
    int turnCounter;
};