#include "field.h"
#include <stdexcept>
#include "robot.h"

Field::Field(int sWidth, int sHeight) {
    if (sWidth < MIN_SIZE || sWidth > MAX_SIZE) {
        throw std::invalid_argument("Недопустимое значение ширины");
    }
    if (sHeight < MIN_SIZE || sHeight > MAX_SIZE) {
        throw std::invalid_argument("Недопустимое значение высоты");
    }

    width = sWidth;
    height = sHeight;

    cells.resize(sHeight);
    for (int row = 0; row < sHeight; row++) {
        cells[row].resize(sWidth);
    }
}

int Field::getWidth() const {
    return width;
}

int Field::getHeight() const {
    return height;
}

bool Field::isOnBoard(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

Cell& Field::getCell(int x, int y) {
    return cells[y][x];
}

const Cell& Field::getCell(int x, int y) const {
    return cells[y][x];
}

bool Field::ifCellIsPassable(int x, int y) const {
    if (!isOnBoard(x, y)) {
        return false;
    }
    return cells[y][x].getIfCellPassable();
}

void Field::placeRobot(Robot& robot, Vectors position) {
    robot.setPosition(position);
    getCell(position.get_x(), position.get_y()).applyStatusesToRobot(robot);
}

bool Field::areValidRobotPositions(const std::vector<Vectors>& positions) const {
    for (size_t i = 0; i < positions.size(); i++) {
        if (ifCellIsPassable(positions[i].get_x(), positions[i].get_y()) == false) {
            return false;
        }
        for (size_t j = i + 1; j < positions.size(); j++) {
            if (positions[i].ifCordinatesAreEqual(positions[j])) {
                return false;
            }
        }
    }
    return true;
}