#pragma once
#include <vector>
#include "field.h"
#include "robot.h"
#include "vectors.h"

class Level {
public:
    Level(Field levelField, std::vector<Robot> levelEnemies, Vectors playerPosition, Vectors allyPosition);

    Field& getField();
    std::vector<Robot>& getEnemies();
    Vectors getPlayerStart() const;
    Vectors getAllyStart() const;

private:
    Field field;
    std::vector<Robot> enemies;
    Vectors playerStart;
    Vectors allyStart;
};