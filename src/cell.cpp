#include "cell.h"
#include <cstdlib>
#include "robot.h"

Cell::Cell() : passability(true) {}

Cell::Cell(bool cellPassability) : passability(cellPassability) {}

bool Cell::getIfCellPassable() const {
    return passability;
}

bool Cell::setCellPassable(bool newPassability) {
    passability = newPassability;
    return true;
}

bool Cell::addStatus(std::unique_ptr<InterfaceStatus> status) {
    if (status == nullptr || (int)statuses.size() >= MAX_STATUSES) {
        return false;
    }
    statuses.push_back(std::move(status));
    return true;
}

void Cell::applyStatusesToRobot(Robot& robot) {
    if (statuses.empty()) {
        return;
    }

    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        robot.addStatus(status->clone());
    }

    int removedIndex = std::rand() % (int)statuses.size();
    statuses.erase(statuses.begin() + removedIndex);
}

int Cell::getStatusesCount() const {
    return (int)statuses.size();
}

std::vector<std::string> Cell::getStatusTexts() const {
    std::vector<std::string> texts;
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        texts.push_back(status->serialize());
    }
    return texts;
}