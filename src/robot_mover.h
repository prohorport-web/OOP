#pragma once
#include <vector>
#include "field.h"
#include "robot.h"
#include "vectors.h"

class RobotMover {
public:
    Robot* findRobotAt(Vectors position, const std::vector<Robot*>& allRobots) const;
    bool tryMove(Robot& robot, Vectors destination, const std::vector<Robot*>& allRobots, Field& field) const;
};