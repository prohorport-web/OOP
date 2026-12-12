#pragma once
#include <vector>
#include "cell_status_generator.h"
#include "level.h"
#include "skill_factory.h"

class RandomLevelGenerator {
public:
    Level generate(int levelNumber) const;

private:
    CellStatusGenerator statusGenerator;
    SkillFactory skillFactory;

    void placeWalls(Field& field, Vectors playerStart) const;
    std::vector<Robot> createEnemies(const Field& field, int levelNumber, Vectors playerStart) const;
};