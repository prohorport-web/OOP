#include "change_notification.h"

void ChangeNotification::remember(const std::vector<Robot*>& robots) {
    snapshots.clear();
    for (const Robot* robot : robots) {
        snapshots.push_back({ robot->getHealth(), robot->getStatusNames() });
    }
}

bool ChangeNotification::contains(const std::vector<std::string>& names, const std::string& name) const {
    for (const std::string& candidate : names) {
        if (candidate == name) {
            return true;
        }
    }
    return false;
}

std::string ChangeNotification::describeChange(const Robot& robot, const Snapshot& before) const {
    std::string text;
    if (robot.getHealth() != before.health) {
        int delta = robot.getHealth() - before.health;
        text = "HP " + std::to_string(before.health) + " -> " + std::to_string(robot.getHealth())
            + " (" + (delta > 0 ? "+" : "") + std::to_string(delta) + ")";
    }
    if (before.health > 0 && robot.isAlive() == false) {
        text = text + " DESTROYED";
    }

    std::vector<std::string> now = robot.getStatusNames();
    for (const std::string& name : now) {
        if (contains(before.statuses, name) == false) {
            text = text + (text.empty() ? "" : ", ") + "+" + name;
        }
    }
    for (const std::string& name : before.statuses) {
        if (contains(now, name) == false) {
            text = text + (text.empty() ? "" : ", ") + "-" + name;
        }
    }

    return text;
}

std::vector<std::string> ChangeNotification::report(const std::vector<Robot*>& robots) const {
    std::vector<std::string> lines;
    for (size_t i = 0; i < robots.size() && i < snapshots.size(); i++) {
        std::string change = describeChange(*robots[i], snapshots[i]);
        if (change.empty() == false) {
            lines.push_back(robots[i]->getName() + ": " + change);
        }
    }
    return lines;
}