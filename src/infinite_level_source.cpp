#include "infinite_level_source.h"

Level InfiniteLevelSource::createLevel(int levelNumber) {
    return generator.generate(levelNumber);
}

bool InfiniteLevelSource::hasLevel(int levelNumber) const {
    return levelNumber >= 1;
}