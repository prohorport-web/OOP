#pragma once
#include <vector>
#include "field.h"
#include "logger_interface.h"
#include "robot.h"
#include "robot_mover.h"
#include "skill_planner.h"

class RobotAi {
public:
    void takeTurn(Robot& robot, const std::vector<Robot*>& allRobots, Field& field, InterfaceLogger& logger) const;

private:
    SkillPlanner skillPlanner;
    RobotMover mover;

    Robot* findNearestOpponent(const Robot& robot, const std::vector<Robot*>& allRobots) const;
    int getSign(int value) const;
    void moveToward(Robot& robot, const Robot& target, const std::vector<Robot*>& allRobots,
        Field& field, InterfaceLogger& logger) const;
};