#include "heal_skill.h"
#include "robot.h"
#include "shield_status.h"

namespace {
    const int ENERGY_COST = 15;
    const int START_HEAL_AMOUNT = 30;
    const int HEAL_UPGRADE = 15;
}

HealSkill::HealSkill() : healAmount(START_HEAL_AMOUNT) {}

SkillType HealSkill::getType() const {
    return SkillType::Heal;
}

std::string HealSkill::getName() const {
    return "Heal";
}

int HealSkill::getEnergyCost() const {
    return ENERGY_COST;
}

bool HealSkill::requiresTarget() const {
    return false;
}

int HealSkill::getRange() const {
    return 0;
}

std::string HealSkill::getUpgradeDescription() const {
    return "heal " + std::to_string(healAmount) + " -> " + std::to_string(healAmount + HEAL_UPGRADE);
}

void HealSkill::upgrade() {
    healAmount = healAmount + HEAL_UPGRADE;
}

bool HealSkill::use(Robot& caster, const SkillContext& context) {
    if (caster.spendEnergy(ENERGY_COST) == false) {
        return false;
    }

    int missingHealth = caster.getMaxHealth() - caster.getHealth();
    int overflow = healAmount - missingHealth;

    caster.heal(healAmount);
    if (overflow > 0) {
        caster.addStatus(std::make_unique<ShieldStatus>(overflow));
    }
    return true;
}