#include "game_loader.h"
#include <fstream>
#include <stdexcept>
#include "skill_factory.h"
#include "status_factory.h"

namespace {
    const int MAX_SKILL_UPGRADES = 50;
    const int MAX_COOLDOWN = 100;
}

std::unique_ptr<GameRules> GameLoader::load(const std::string& path, std::string& errorMessage) const {
    try {
        std::ifstream file(path);
        if (file.is_open() == false) {
            throw std::runtime_error("save file not found: " + path);
        }

        LoadedData data;
        std::string text;
        int lineNumber = 0;
        while (std::getline(file, text)) {
            lineNumber++;
            if (text.empty()) {
                continue;
            }
            try {
                TextLine line(text);
                readLine(line, data);
            }
            catch (const std::exception& error) {
                throw std::runtime_error("line " + std::to_string(lineNumber) + ": " + error.what());
            }
        }

        if (data.isEnded == false || data.fieldReader.hasField() == false || data.player == nullptr || data.ally == nullptr) {
            throw std::runtime_error("save file is incomplete");
        }
        return std::make_unique<GameRules>(data.fieldReader.takeField(), std::move(*data.player), std::move(*data.ally),
            std::move(data.enemies), data.levelNumber, data.turnCounter);
    }
    catch (const std::exception& error) {
        errorMessage = error.what();
        return nullptr;
    }
}

void GameLoader::readLine(TextLine& line, LoadedData& data) const {
    if (data.fieldReader.readLine(line)) {
        return;
    }

    const std::string& keyword = line.getKeyword();
    if (keyword == "LEVEL") {
        data.levelNumber = line.readInt("level number");
    }
    else if (keyword == "TURN") {
        data.turnCounter = line.readInt("turn counter");
    }
    else if (keyword == "ROBOT") {
        readRobot(line, data);
    }
    else if (keyword == "SKILL") {
        readSkill(line, data);
    }
    else if (keyword == "STATUS") {
        std::unique_ptr<InterfaceStatus> status = StatusFactory().createFromText(line.readRest());
        if (data.currentRobot == nullptr || status == nullptr) {
            throw std::runtime_error("incorrect robot status");
        }
        data.currentRobot->addStatus(std::move(status));
    }
    else if (keyword == "END") {
        data.isEnded = true;
    }
    else {
        throw std::runtime_error("unknown line type: " + keyword);
    }
}

void GameLoader::readRobot(TextLine& line, LoadedData& data) const {
    std::string role = line.readWord("role");
    std::string name = line.readWord("name");
    Vectors position = data.fieldReader.readPosition(line);
    int health = line.readInt("health");
    int maxHealth = line.readInt("max health");
    int energy = line.readInt("energy");
    int maxEnergy = line.readInt("max energy");
    int attack = line.readInt("attack");
    int exp = line.readInt("experience");
    int expToNextRank = line.readInt("experience to next rank");
    int pendingRankUps = line.readInt("pending rank ups");
    line.ensureEnd();

    Robot robot(name, maxHealth, maxEnergy, attack, role == "ENEMY", position);
    if (robot.restoreStats(health, maxHealth, energy, maxEnergy, attack, exp, expToNextRank, pendingRankUps) == false) {
        throw std::runtime_error("incorrect robot characteristics");
    }

    if (role == "PLAYER" && data.player == nullptr) {
        data.player = std::make_unique<Robot>(std::move(robot));
        data.currentRobot = data.player.get();
    }
    else if (role == "ALLY" && data.ally == nullptr) {
        data.ally = std::make_unique<Robot>(std::move(robot));
        data.currentRobot = data.ally.get();
    }
    else if (role == "ENEMY") {
        data.enemies.push_back(std::move(robot));
        data.currentRobot = &data.enemies.back();
    }
    else {
        throw std::runtime_error("incorrect or repeated robot role: " + role);
    }
}

void GameLoader::readSkill(TextLine& line, LoadedData& data) const {
    SkillFactory skillFactory;
    SkillType type;
    if (data.currentRobot == nullptr || skillFactory.parseTypeText(line.readWord("skill"), type) == false) {
        throw std::runtime_error("incorrect skill");
    }
    int upgradesCount = line.readInt("upgrades count");
    int cooldown = line.readInt("cooldown");
    line.ensureEnd();
    if (upgradesCount < 0 || upgradesCount > MAX_SKILL_UPGRADES || cooldown < 0 || cooldown > MAX_COOLDOWN) {
        throw std::runtime_error("skill upgrades or cooldown are out of range");
    }

    SkillSet& skills = data.currentRobot->getSkillSet();
    if (skills.add(skillFactory.create(type)) == false) {
        throw std::runtime_error("repeated skill");
    }
    int skillIndex = skills.getCount() - 1;
    for (int i = 0; i < upgradesCount; i++) {
        skills.upgrade(skillIndex);
    }
    skills.startCooldown(skillIndex, cooldown);
}