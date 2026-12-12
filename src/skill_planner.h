#pragma once
#include <vector>
#include "field.h"
#include "logger_interface.h"
#include "robot.h"
#include "robot_mover.h"

class SkillPlanner {
public:
    void useSkills(Robot& robot, const Robot& enemyTarget, const std::vector<Robot*>& allRobots,
        Field& field, InterfaceLogger& logger) const;

private:
    RobotMover mover;

    bool chooseTarget(const Robot& robot, const InterfaceSkill& skill, const Robot& enemyTarget,
        const std::vector<Robot*>& allRobots, const Field& field, Vectors& chosenTarget) const;
    bool chooseTeleportTarget(const Robot& robot, const InterfaceSkill& skill, const Robot& enemyTarget,
        const std::vector<Robot*>& allRobots, const Field& field, Vectors& chosenTarget) const;
};