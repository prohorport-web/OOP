#pragma once
#include <string>
#include <vector>
#include "skill_context.h"
#include "skill_type.h"
#include "vectors.h"

class Robot;
class Field;

class InterfaceSkill {
public:
    virtual ~InterfaceSkill() = default;
    virtual SkillType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual int getEnergyCost() const = 0;
    virtual bool requiresTarget() const = 0;
    virtual int getRange() const = 0;
    virtual std::string getUpgradeDescription() const = 0;
    virtual void upgrade() = 0;
    virtual bool use(Robot& caster, const SkillContext& context) = 0;
};