#include "level_file_reader.h"
#include <fstream>
#include <stdexcept>
#include "skill_factory.h"

std::vector<Level> LevelFileReader::readLevels(const std::string& path) const {
    std::ifstream file(path);
    if (file.is_open() == false) {
        throw std::runtime_error("levels file not found: " + path);
    }

    std::vector<Level> levels;
    LevelData data;
    bool isInsideLevel = false;
    std::string text;
    int lineNumber = 0;

    while (std::getline(file, text)) {
        lineNumber++;
        if (text.empty()) {
            continue;
        }
        try {
            TextLine line(text);
            if (line.getKeyword() == "LEVEL") {
                data = LevelData();
                isInsideLevel = true;
            }
            else if (isInsideLevel == false) {
                throw std::runtime_error("expected LEVEL");
            }
            else if (line.getKeyword() == "END") {
                levels.push_back(buildLevel(data));
                isInsideLevel = false;
            }
            else {
                readLine(line, data);
            }
        }
        catch (const std::exception& error) {
            throw std::runtime_error("levels file, line " + std::to_string(lineNumber) + ": " + error.what());
        }
    }

    if (isInsideLevel || levels.empty()) {
        throw std::runtime_error("levels file is empty or the last level has no END");
    }
    return levels;
}

void LevelFileReader::readLine(TextLine& line, LevelData& data) const {
    if (data.fieldReader.readLine(line)) {
        return;
    }

    const std::string& keyword = line.getKeyword();
    if (keyword == "PLAYER") {
        data.playerStart = data.fieldReader.readPosition(line);
        data.hasPlayer = true;
    }
    else if (keyword == "ALLY") {
        data.allyStart = data.fieldReader.readPosition(line);
        data.hasAlly = true;
    }
    else if (keyword == "ENEMY") {
        readEnemy(line, data);
    }
    else {
        throw std::runtime_error("unknown line type: " + keyword);
    }
}

void LevelFileReader::readEnemy(TextLine& line, LevelData& data) const {
    std::string name = line.readWord("name");
    int health = line.readInt("health");
    int attack = line.readInt("attack");
    Vectors position = data.fieldReader.readPosition(line);
    Robot enemy(name, health, 50, attack, true, position);

    std::string skillText = line.readRest();
    if (skillText.empty() == false) {
        SkillFactory skillFactory;
        SkillType skillType;
        if (skillFactory.parseTypeText(skillText, skillType) == false) {
            throw std::runtime_error("unknown skill: " + skillText);
        }
        enemy.getSkillSet().add(skillFactory.create(skillType));
    }
    data.enemies.push_back(std::move(enemy));
}

Level LevelFileReader::buildLevel(LevelData& data) const {
    if (data.fieldReader.hasField() == false || data.hasPlayer == false || data.hasAlly == false) {
        throw std::runtime_error("level needs FIELD, PLAYER and ALLY lines");
    }
    return Level(data.fieldReader.takeField(), std::move(data.enemies), data.playerStart, data.allyStart);
}
