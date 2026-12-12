#include "robot_ai.h"

void RobotAi::takeTurn(Robot& robot, const std::vector<Robot*>& allRobots, Field& field, InterfaceLogger& logger) const {
    if (robot.isAlive() == false) {
        return;
    }

    Robot* target = findNearestOpponent(robot, allRobots);
    if (target == nullptr) {
        return;
    }

    skillPlanner.useSkills(robot, *target, allRobots, field, logger);

    if (robot.getPosition().distanceCalculation(target->getPosition()) <= 1) {
        if (robot.interact(*target)) {
            logger.log(LogLevel::GameInfo, robot.getName() + " attacked " + target->getName());
        }
    }
    else if (robot.canMove()) {
        moveToward(robot, *target, allRobots, field, logger);
    }
}

Robot* RobotAi::findNearestOpponent(const Robot& robot, const std::vector<Robot*>& allRobots) const {
    Robot* nearest = nullptr;
    int nearestDistance = 0;
    for (Robot* candidate : allRobots) {
        if (candidate->isAlive() == false || robot.isOpponentOf(*candidate) == false) {
            continue;
        }
        int distance = robot.getPosition().distanceCalculation(candidate->getPosition());
        if (nearest == nullptr || distance < nearestDistance) {
            nearest = candidate;
            nearestDistance = distance;
        }
    }
    return nearest;
}

int RobotAi::getSign(int value) const {
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

void RobotAi::moveToward(Robot& robot, const Robot& target, const std::vector<Robot*>& allRobots,
    Field& field, InterfaceLogger& logger) const {
    Vectors position = robot.getPosition();
    int dx = getSign(target.getPosition().get_x() - position.get_x());
    int dy = getSign(target.getPosition().get_y() - position.get_y());

    Vectors steps[2] = {
        Vectors(position.get_x() + dx, position.get_y()),
        Vectors(position.get_x(), position.get_y() + dy)
    };

    for (const Vectors& step : steps) {
        if (step.ifCordinatesAreEqual(position) == false && mover.tryMove(robot, step, allRobots, field)) {
            logger.log(LogLevel::GameInfo, robot.getName() + " moved to " + step.toString());
            return;
        }
    }
}