#pragma once
#include <vector>
#include "vectors.h"

class Field;
class Robot;

class SkillContext {
public:
    SkillContext(Field& gameField, const std::vector<Robot*>& allRobots, Vectors targetPosition);

    Field& getField() const;
    const std::vector<Robot*>& getRobots() const;
    Vectors getTarget() const;

private:
    Field& field;
    const std::vector<Robot*>& robots;
    Vectors target;
};