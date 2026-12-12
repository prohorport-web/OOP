#pragma once
#include <vector>
#include "cell.h"
#include "vectors.h"

class Robot;

class Field {
public:
    Field(int sWidth, int sHeight);

    int getWidth() const;
    int getHeight() const;
    bool isOnBoard(int x, int y) const;
    Cell& getCell(int x, int y);
    const Cell& getCell(int x, int y) const;
    bool ifCellIsPassable(int x, int y) const;

    bool areValidRobotPositions(const std::vector<Vectors>& positions) const;

    void placeRobot(Robot& robot, Vectors position);

private:
    static const int MIN_SIZE = 5;
    static const int MAX_SIZE = 20;
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;
};