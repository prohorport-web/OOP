#pragma once
#include "level.h"
#include "random_level_generator.h"

template <int LevelsCount>
class RandomLevelSource {
    static_assert(LevelsCount > 0, "levels count must be positive");

public:
    Level createLevel(int levelNumber) {
        return generator.generate(levelNumber);
    }

    bool hasLevel(int levelNumber) const {
        return levelNumber >= 1 && levelNumber <= LevelsCount;
    }

private:
    RandomLevelGenerator generator;
};