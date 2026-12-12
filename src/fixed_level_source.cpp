#include "fixed_level_source.h"

FixedLevelSource::FixedLevelSource(const std::string& levelsFilePath)
    : filePath(levelsFilePath), levelsCount((int)reader.readLevels(levelsFilePath).size()) {}

Level FixedLevelSource::createLevel(int levelNumber) {
    std::vector<Level> levels = reader.readLevels(filePath);
    return std::move(levels.at(levelNumber - 1));
}

bool FixedLevelSource::hasLevel(int levelNumber) const {
    return levelNumber >= 1 && levelNumber <= levelsCount;
}