#include "strike_skill.h"
#include "overload_status.h"
#include "robot.h"

namespace {
    const int ENERGY_COST = 20;
    const int DAMAGE = 15;
    const int START_RADIUS = 1;
    const int EXP_PER_HIT = 10;
}

StrikeSkill::StrikeSkill() : radius(START_RADIUS) {}

SkillType StrikeSkill::getType() const {
    return SkillType::Strike;
}

std::string StrikeSkill::getName() const {
    return "Strike";
}

int StrikeSkill::getEnergyCost() const {
    return ENERGY_COST;
}

bool StrikeSkill::requiresTarget() const {
    return false;
}

int StrikeSkill::getRange() const {
    return radius;
}

std::string StrikeSkill::getUpgradeDescription() const {
    return "radius " + std::to_string(radius) + " -> " + std::to_string(radius + 1);
}

void StrikeSkill::upgrade() {
    radius = radius + 1;
}

bool StrikeSkill::use(Robot& caster, const SkillContext& context) {
    std::vector<Robot*> victims;
    for (Robot* candidate : context.getRobots()) {
        if (candidate->isAlive() && caster.isOpponentOf(*candidate)
            && caster.getPosition().chebyshevDistanceCalculation(candidate->getPosition()) <= radius) {
            victims.push_back(candidate);
        }
    }

    if (victims.empty() || caster.spendEnergy(ENERGY_COST) == false) {
        return false;
    }

    for (Robot* victim : victims) {
        victim->takeDamage(DAMAGE);
        victim->addStatus(std::make_unique<OverloadStatus>());
        caster.addExp(EXP_PER_HIT);
    }
    return true;
}