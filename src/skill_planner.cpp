#include "skill_planner.h"

namespace {
    const int COOLDOWN_TURNS = 5;
    const int HEAL_HEALTH_PERCENT = 50;
}

void SkillPlanner::useSkills(Robot& robot, const Robot& enemyTarget, const std::vector<Robot*>& allRobots,
    Field& field, InterfaceLogger& logger) const {
    SkillSet& skills = robot.getSkillSet();
    for (int i = 0; i < skills.getCount(); i++) {
        Vectors chosenTarget;
        if (skills.isReady(i)
            && chooseTarget(robot, *skills.get(i), enemyTarget, allRobots, field, chosenTarget)
            && robot.useSkill(i, SkillContext(field, allRobots, chosenTarget))) {
            skills.startCooldown(i, COOLDOWN_TURNS);
            logger.log(LogLevel::GameInfo, robot.getName() + " used " + skills.get(i)->getName()
                + " targeting " + chosenTarget.toString());
        }
    }
}

bool SkillPlanner::chooseTarget(const Robot& robot, const InterfaceSkill& skill, const Robot& enemyTarget,
    const std::vector<Robot*>& allRobots, const Field& field, Vectors& chosenTarget) const {
    switch (skill.getType()) {
    case SkillType::Heal:
        chosenTarget = robot.getPosition();
        return robot.getHealth() * 100 <= robot.getMaxHealth() * HEAL_HEALTH_PERCENT;
    case SkillType::Teleport:
        return chooseTeleportTarget(robot, skill, enemyTarget, allRobots, field, chosenTarget);
    default:
        chosenTarget = enemyTarget.getPosition();
        return true;
    }
}

bool SkillPlanner::chooseTeleportTarget(const Robot& robot, const InterfaceSkill& skill, const Robot& enemyTarget,
    const std::vector<Robot*>& allRobots, const Field& field, Vectors& chosenTarget) const {
    Vectors targetPosition = enemyTarget.getPosition();
    int bestDistance = robot.getPosition().distanceCalculation(targetPosition);
    if (bestDistance <= 1) {
        return false;
    }

    bool isFound = false;
    for (int y = 0; y < field.getHeight(); y++) {
        for (int x = 0; x < field.getWidth(); x++) {
            Vectors candidate(x, y);
            if (robot.getPosition().distanceCalculation(candidate) > skill.getRange()
                || field.ifCellIsPassable(x, y) == false
                || mover.findRobotAt(candidate, allRobots) != nullptr) {
                continue;
            }
            int distance = candidate.distanceCalculation(targetPosition);
            if (distance < bestDistance) {
                isFound = true;
                bestDistance = distance;
                chosenTarget = candidate;
            }
        }
    }
    return isFound;
}