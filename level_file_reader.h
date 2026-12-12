#pragma once
#include <string>
#include <vector>
#include "field_text_reader.h"
#include "level.h"
#include "text_line.h"

class LevelFileReader {
public:
    std::vector<Level> readLevels(const std::string& path) const;

private:
    struct LevelData {
        FieldTextReader fieldReader;
        std::vector<Robot> enemies;
        Vectors playerStart;
        Vectors allyStart;
        bool hasPlayer = false;
        bool hasAlly = false;
    };

    void readLine(TextLine& line, LevelData& data) const;
    void readEnemy(TextLine& line, LevelData& data) const;
    Level buildLevel(LevelData& data) const;
};