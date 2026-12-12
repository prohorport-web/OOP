#pragma once
#include <string>
#include "level.h"
#include "level_file_reader.h"

class FixedLevelSource {
public:
    explicit FixedLevelSource(const std::string& levelsFilePath);

    Level createLevel(int levelNumber);
    bool hasLevel(int levelNumber) const;

private:
    std::string filePath;
    int levelsCount;
    LevelFileReader reader;
};