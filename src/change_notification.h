#pragma once
#include <string>
#include <vector>
#include "robot.h"

class ChangeNotification {
public:
    void remember(const std::vector<Robot*>& robots);
    std::vector<std::string> report(const std::vector<Robot*>& robots) const;

private:
    struct Snapshot {
        int health;
        std::vector<std::string> statuses;
    };
    std::vector<Snapshot> snapshots;

    std::string describeChange(const Robot& robot, const Snapshot& before) const;
    bool contains(const std::vector<std::string>& names, const std::string& name) const;
};