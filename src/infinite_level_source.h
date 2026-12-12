#pragma once
#include "level.h"
#include "random_level_generator.h"

class InfiniteLevelSource {
public:
    Level createLevel(int levelNumber);
    bool hasLevel(int levelNumber) const;

private:
    RandomLevelGenerator generator;
};