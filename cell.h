#pragma once
#include <memory>
#include <string>
#include <vector>
#include "status_interface.h"

class Robot;

class Cell {
public:
    Cell();
    explicit Cell(bool cellPassability);

    bool getIfCellPassable() const;
    bool setCellPassable(bool newPassability);
    bool addStatus(std::unique_ptr<InterfaceStatus> status);
    void applyStatusesToRobot(Robot& robot);
    int getStatusesCount() const;
    std::vector<std::string> getStatusTexts() const;

private:
    static const int MAX_STATUSES = 2;
    bool passability;
    std::vector<std::unique_ptr<InterfaceStatus>> statuses;
};