#include "ranged_strike_skill.h"
#include "burn_status.h"

namespace {
    const int ENERGY_COST = 25;
    const int START_RADIUS = 3;
    const int START_DAMAGE = 20;
    const int DAMAGE_UPGRADE = 10;
    const int BURN_TURNS = 3;
    const int BURN_DAMAGE = 5;
    const int EXP_PER_HIT = 10;
}

RangedStrikeSkill::RangedStrikeSkill() : radius(START_RADIUS), damage(START_DAMAGE) {}

SkillType RangedStrikeSkill::getType() const {
    return SkillType::RangedStrike;
}

std::string RangedStrikeSkill::getName() const {
    return "Ranged Strike";
}

int RangedStrikeSkill::getEnergyCost() const {
    return ENERGY_COST;
}

bool RangedStrikeSkill::requiresTarget() const {
    return true;
}

int RangedStrikeSkill::getRange() const {
    return radius;
}

std::string RangedStrikeSkill::getUpgradeDescription() const {
    return "damage " + std::to_string(damage) + " -> " + std::to_string(damage + DAMAGE_UPGRADE);
}

void RangedStrikeSkill::upgrade() {
    damage = damage + DAMAGE_UPGRADE;
}

bool RangedStrikeSkill::use(Robot& caster, const SkillContext& context) {
    Robot* victim = mover.findRobotAt(context.getTarget(), context.getRobots());
    if (victim == nullptr || caster.isOpponentOf(*victim) == false) {
        return false;
    }
    if (caster.getPosition().distanceCalculation(context.getTarget()) > radius) {
        return false;
    }
    if (caster.spendEnergy(ENERGY_COST) == false) {
        return false;
    }

    victim->takeDamage(damage);
    victim->addStatus(std::make_unique<BurnStatus>(BURN_TURNS, BURN_DAMAGE));
    caster.addExp(EXP_PER_HIT);
    return true;
}