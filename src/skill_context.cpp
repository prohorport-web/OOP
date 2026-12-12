#include "skill_context.h"

SkillContext::SkillContext(Field& gameField, const std::vector<Robot*>& allRobots, Vectors targetPosition)
    : field(gameField), robots(allRobots), target(targetPosition) {}

Field& SkillContext::getField() const {
    return field;
}

const std::vector<Robot*>& SkillContext::getRobots() const {
    return robots;
}

Vectors SkillContext::getTarget() const {
    return target;
}