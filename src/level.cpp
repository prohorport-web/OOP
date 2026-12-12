#include "level.h"
#include <stdexcept>

Level::Level(Field levelField, std::vector<Robot> levelEnemies, Vectors playerPosition, Vectors allyPosition)
    : field(std::move(levelField)), enemies(std::move(levelEnemies)), playerStart(playerPosition), allyStart(allyPosition) {
    std::vector<Vectors> positions = { playerStart, allyStart };
    for (const Robot& enemy : enemies) {
        positions.push_back(enemy.getPosition());
    }
    if (field.areValidRobotPositions(positions) == false) {
        throw std::invalid_argument("robots must stand on different passable cells of the field");
    }
}

Field& Level::getField() {
    return field;
}

std::vector<Robot>& Level::getEnemies() {
    return enemies;
}

Vectors Level::getPlayerStart() const {
    return playerStart;
}

Vectors Level::getAllyStart() const {
    return allyStart;
}