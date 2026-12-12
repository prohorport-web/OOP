#include "random_level_generator.h"
#include <cstdlib>

namespace {
    const int FIELD_SIZE = 10;
    const int WALLS_COUNT = 7;
    const int ENEMIES_COUNT = 4;
    const int MIN_DISTANCE_TO_PLAYER = 3;
    const Vectors PLAYER_START(0, 0);
    const Vectors ALLY_START(0, 1);
}

Level RandomLevelGenerator::generate(int levelNumber) const {
    Field field(FIELD_SIZE, FIELD_SIZE);
    placeWalls(field, PLAYER_START);
    statusGenerator.fillField(field, levelNumber);
    std::vector<Robot> enemies = createEnemies(field, levelNumber, PLAYER_START);
    return Level(std::move(field), std::move(enemies), PLAYER_START, ALLY_START);
}

void RandomLevelGenerator::placeWalls(Field& field, Vectors playerStart) const {
    int placedWalls = 0;
    while (placedWalls < WALLS_COUNT) {
        Vectors position(std::rand() % field.getWidth(), std::rand() % field.getHeight());
        if (field.ifCellIsPassable(position.get_x(), position.get_y()) == false
            || position.distanceCalculation(playerStart) <= 2) {
            continue;
        }
        field.getCell(position.get_x(), position.get_y()).setCellPassable(false);
        placedWalls++;
    }
}

std::vector<Robot> RandomLevelGenerator::createEnemies(const Field& field, int levelNumber, Vectors playerStart) const {
    std::string enemyNames[] = { "Borik", "Artemos", "Volodya", "Vitek" };
    std::vector<Robot> enemies;

    while ((int)enemies.size() < ENEMIES_COUNT) {
        Vectors position(std::rand() % field.getWidth(), std::rand() % field.getHeight());
        if (field.ifCellIsPassable(position.get_x(), position.get_y()) == false
            || position.distanceCalculation(playerStart) < MIN_DISTANCE_TO_PLAYER
            || position.ifCordinatesAreEqual(ALLY_START)) {
            continue;
        }

        bool isOccupied = false;
        for (const Robot& enemy : enemies) {
            isOccupied = isOccupied || enemy.getPosition().ifCordinatesAreEqual(position);
        }
        if (isOccupied) {
            continue;
        }

        int health = std::rand() % 31 + 40;
        int attack = std::rand() % 9 + 10;
        Robot enemy(enemyNames[enemies.size()], health, 50, attack, true, position);
        enemy.increaseRank(levelNumber - 1);
        enemy.getSkillSet().add(skillFactory.createRandomEnemySkill());
        enemies.push_back(std::move(enemy));
    }
    return enemies;
}