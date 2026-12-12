#include "game_rules.h"
#include <stdexcept>
#include "skill_factory.h"

GameRules::GameRules(Level&& firstLevel)
    : field(std::move(firstLevel.getField())),
    player("Taya", 100, 50, 20, false, firstLevel.getPlayerStart()),
    ally("Sanya", 80, 40, 15, false, firstLevel.getAllyStart()),
    enemies(std::move(firstLevel.getEnemies())),
    levelNumber(1),
    turnCounter(0) {
    ally.getSkillSet().add(SkillFactory().create(SkillType::Heal));
}

GameRules::GameRules(Field&& savedField, Robot&& savedPlayer, Robot&& savedAlly,
    std::vector<Robot>&& savedEnemies, int savedLevelNumber, int savedTurnCounter)
    : field(std::move(savedField)),
    player(std::move(savedPlayer)),
    ally(std::move(savedAlly)),
    enemies(std::move(savedEnemies)),
    levelNumber(savedLevelNumber),
    turnCounter(savedTurnCounter) {
    if (levelNumber < 1 || turnCounter < 0) {
        throw std::invalid_argument("level number or turn counter is invalid");
    }

    std::vector<Vectors> positions;
    for (const Robot* robot : { &player, &ally }) {
        if (robot->isAlive()) {
            positions.push_back(robot->getPosition());
        }
    }
    for (const Robot& enemy : enemies) {
        if (enemy.isAlive()) {
            positions.push_back(enemy.getPosition());
        }
    }
    if (field.areValidRobotPositions(positions) == false) {
        throw std::invalid_argument("robots must stand on different passable cells");
    }
}

Field& GameRules::getField() {
    return field;
}

const Field& GameRules::getField() const {
    return field;
}

Robot& GameRules::getPlayer() {
    return player;
}

const Robot& GameRules::getPlayer() const {
    return player;
}

Robot& GameRules::getAlly() {
    return ally;
}

const Robot& GameRules::getAlly() const {
    return ally;
}

std::vector<Robot>& GameRules::getEnemies() {
    return enemies;
}

const std::vector<Robot>& GameRules::getEnemies() const {
    return enemies;
}

int GameRules::getLevelNumber() const {
    return levelNumber;
}

int GameRules::getTurnCounter() const {
    return turnCounter;
}

void GameRules::increaseTurnCounter() {
    turnCounter = turnCounter + 1;
}

std::vector<Robot*> GameRules::getAllRobots() {
    std::vector<Robot*> allRobots = { &player, &ally };
    for (Robot& enemy : enemies) {
        allRobots.push_back(&enemy);
    }
    return allRobots;
}

bool GameRules::areAllEnemiesDead() const {
    for (const Robot& enemy : enemies) {
        if (enemy.isAlive()) {
            return false;
        }
    }
    return true;
}

void GameRules::removeDeadEnemies() {
    for (int i = (int)enemies.size() - 1; i >= 0; i--) {
        if (enemies[i].isAlive() == false) {
            enemies.erase(enemies.begin() + i);
        }
    }
}

void GameRules::startNextLevel(Level&& nextLevel) {
    field = std::move(nextLevel.getField());
    enemies = std::move(nextLevel.getEnemies());
    player.prepareForNewLevel(nextLevel.getPlayerStart());
    ally.prepareForNewLevel(nextLevel.getAllyStart());
    ally.heal(ally.getMaxHealth());
    levelNumber = levelNumber + 1;
    turnCounter = 0;
}