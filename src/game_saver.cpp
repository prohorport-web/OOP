#include "game_saver.h"
#include <fstream>
#include "skill_factory.h"

bool GameSaver::save(const GameRules& rules, const std::string& path, std::string& errorMessage) const {
    std::ofstream file(path);
    if (file.is_open() == false) {
        errorMessage = "cannot open the file for writing: " + path;
        return false;
    }

    file << "LEVEL " << rules.getLevelNumber() << "\n";
    file << "TURN " << rules.getTurnCounter() << "\n";

    const Field& field = rules.getField();
    file << "FIELD " << field.getWidth() << " " << field.getHeight() << "\n";
    for (int y = 0; y < field.getHeight(); y++) {
        for (int x = 0; x < field.getWidth(); x++) {
            const Cell& cell = field.getCell(x, y);
            if (cell.getIfCellPassable() == false) {
                file << "WALL " << x << " " << y << "\n";
            }
            for (const std::string& statusText : cell.getStatusTexts()) {
                file << "CELLSTATUS " << x << " " << y << " " << statusText << "\n";
            }
        }
    }

    writeRobot(file, "PLAYER", rules.getPlayer());
    writeRobot(file, "ALLY", rules.getAlly());
    for (const Robot& enemy : rules.getEnemies()) {
        writeRobot(file, "ENEMY", enemy);
    }
    file << "END\n";

    if (file.good() == false) {
        errorMessage = "error while writing the file: " + path;
        return false;
    }
    return true;
}

void GameSaver::writeRobot(std::ofstream& file, const std::string& role, const Robot& robot) const {
    file << "ROBOT " << role << " " << robot.getName() << " "
        << robot.getPosition().get_x() << " " << robot.getPosition().get_y() << " "
        << robot.getHealth() << " " << robot.getMaxHealth() << " "
        << robot.getEnergy() << " " << robot.getMaxEnergy() << " "
        << robot.getAttack() << " " << robot.getCurrentExp() << " "
        << robot.getExpToNextRank() << " " << robot.getPendingRankUps() << "\n";

    SkillFactory skillFactory;
    const SkillSet& skills = robot.getSkillSet();
    for (int i = 0; i < skills.getCount(); i++) {
        file << "SKILL " << skillFactory.getTypeText(skills.get(i)->getType()) << " "
            << skills.getUpgradeCount(i) << " " << skills.getCooldown(i) << "\n";
    }
    for (const std::string& statusText : robot.getStatusTexts()) {
        file << "STATUS " << statusText << "\n";
    }
}