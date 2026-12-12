#include "robot_mover.h"

Robot* RobotMover::findRobotAt(Vectors position, const std::vector<Robot*>& allRobots) const {
    for (Robot* candidate : allRobots) {
        if (candidate->isAlive() && candidate->getPosition().ifCordinatesAreEqual(position)) {
            return candidate;
        }
    }
    return nullptr;
}

bool RobotMover::tryMove(Robot& robot, Vectors destination, const std::vector<Robot*>& allRobots, Field& field) const {
    if (field.ifCellIsPassable(destination.get_x(), destination.get_y()) == false) {
        return false;
    }
    if (findRobotAt(destination, allRobots) != nullptr) {
        return false;
    }
    field.placeRobot(robot, destination);
    return true;
}