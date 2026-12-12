#include "skill_factory.h"
#include <cstdlib>
#include "heal_skill.h"
#include "ranged_strike_skill.h"
#include "strike_skill.h"
#include "teleport_skill.h"

std::unique_ptr<InterfaceSkill> SkillFactory::create(SkillType type) const {
    switch (type) {
    case SkillType::Strike:
        return std::make_unique<StrikeSkill>();
    case SkillType::RangedStrike:
        return std::make_unique<RangedStrikeSkill>();
    case SkillType::Heal:
        return std::make_unique<HealSkill>();
    case SkillType::Teleport:
        return std::make_unique<TeleportSkill>();
    }
    return nullptr;
}

std::vector<SkillType> SkillFactory::getAllTypes() const {
    return { SkillType::Strike, SkillType::RangedStrike, SkillType::Heal, SkillType::Teleport };
}

std::unique_ptr<InterfaceSkill> SkillFactory::createRandomEnemySkill() const {
    std::vector<SkillType> enemyTypes = { SkillType::Heal, SkillType::Teleport };
    return create(enemyTypes[std::rand() % (int)enemyTypes.size()]);
}

std::string SkillFactory::getTypeText(SkillType type) const {
    switch (type) {
    case SkillType::Strike:
        return "Strike";
    case SkillType::RangedStrike:
        return "RangedStrike";
    case SkillType::Heal:
        return "Heal";
    case SkillType::Teleport:
        return "Teleport";
    }
    return "";
}

bool SkillFactory::parseTypeText(const std::string& text, SkillType& type) const {
    for (SkillType candidate : getAllTypes()) {
        if (getTypeText(candidate) == text) {
            type = candidate;
            return true;
        }
    }
    return false;
}