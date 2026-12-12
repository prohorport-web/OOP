#include "cell_status_generator.h"
#include <algorithm>
#include <cstdlib>

namespace {
    const int FIRST_LEVEL_ZERO_PERCENT = 70;
    const int ZERO_PERCENT_STEP = 10;
    const int MIN_ZERO_PERCENT = 20;
}

int CellStatusGenerator::rollStatusCount(int levelNumber) const {
    int zeroPercent = std::max(MIN_ZERO_PERCENT, FIRST_LEVEL_ZERO_PERCENT - ZERO_PERCENT_STEP * (levelNumber - 1));
    int onePercent = (100 - zeroPercent) * 5 / 6;

    int roll = std::rand() % 100;
    if (roll < zeroPercent) {
        return 0;
    }
    if (roll < zeroPercent + onePercent) {
        return 1;
    }
    return 2;
}

void CellStatusGenerator::fillField(Field& field, int levelNumber) const {
    for (int y = 0; y < field.getHeight(); y++) {
        for (int x = 0; x < field.getWidth(); x++) {
            Cell& cell = field.getCell(x, y);
            if (cell.getIfCellPassable() == false) {
                continue;
            }
            int statusCount = rollStatusCount(levelNumber);
            for (int i = 0; i < statusCount; i++) {
                cell.addStatus(statusFactory.createRandomStatus());
            }
        }
    }
}