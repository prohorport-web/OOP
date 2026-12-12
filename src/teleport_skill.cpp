#include "teleport_skill.h"
#include <algorithm>

namespace {
    const int START_ENERGY_COST = 30;
    const int MIN_ENERGY_COST = 10;
    const int ENERGY_COST_REDUCTION = 5;
    const int RANGE = 5;
}

TeleportSkill::TeleportSkill() : range(RANGE), energyCost(START_ENERGY_COST) {}

SkillType TeleportSkill::getType() const {
    return SkillType::Teleport;
}

std::string TeleportSkill::getName() const {
    return "Teleport";
}

int TeleportSkill::getEnergyCost() const {
    return energyCost;
}

bool TeleportSkill::requiresTarget() const {
    return true;
}

int TeleportSkill::getRange() const {
    return range;
}

std::string TeleportSkill::getUpgradeDescription() const {
    int newCost = std::max(energyCost - ENERGY_COST_REDUCTION, MIN_ENERGY_COST);
    return "energy cost " + std::to_string(energyCost) + " -> " + std::to_string(newCost);
}

void TeleportSkill::upgrade() {
    energyCost = std::max(energyCost - ENERGY_COST_REDUCTION, MIN_ENERGY_COST);
}

bool TeleportSkill::use(Robot& caster, const SkillContext& context) {
    if (caster.getEnergy() < energyCost) {
        return false;
    }
    if (caster.getPosition().distanceCalculation(context.getTarget()) > range) {
        return false;
    }
    if (mover.tryMove(caster, context.getTarget(), context.getRobots(), context.getField()) == false) {
        return false;
    }
    caster.spendEnergy(energyCost);
    return true;
}