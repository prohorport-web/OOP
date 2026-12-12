#pragma once
#include "robot_mover.h"
#include "skill_interface.h"

class RangedStrikeSkill : public InterfaceSkill {
public:
    RangedStrikeSkill();
    SkillType getType() const override;
    std::string getName() const override;
    int getEnergyCost() const override;
    bool requiresTarget() const override;
    int getRange() const override;
    std::string getUpgradeDescription() const override;
    void upgrade() override;
    bool use(Robot& caster, const SkillContext& context) override;

private:
    int radius;
    int damage;
    RobotMover mover;
};