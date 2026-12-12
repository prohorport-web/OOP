#include "skill_set.h"

bool SkillSet::add(std::unique_ptr<InterfaceSkill> skill) {
    if (skill == nullptr || contains(skill->getType())) {
        return false;
    }
    skills.push_back(std::move(skill));
    upgradeCounts.push_back(0);
    cooldowns.push_back(0);
    return true;
}

bool SkillSet::contains(SkillType type) const {
    for (const std::unique_ptr<InterfaceSkill>& skill : skills) {
        if (skill->getType() == type) {
            return true;
        }
    }
    return false;
}

int SkillSet::getCount() const {
    return (int)skills.size();
}

InterfaceSkill* SkillSet::get(int index) const {
    if (index < 0 || index >= getCount()) {
        return nullptr;
    }
    return skills[index].get();
}

bool SkillSet::upgrade(int index) {
    InterfaceSkill* skill = get(index);
    if (skill == nullptr) {
        return false;
    }
    skill->upgrade();
    upgradeCounts[index] = upgradeCounts[index] + 1;
    return true;
}

bool SkillSet::isReady(int index) const {
    return index >= 0 && index < getCount() && cooldowns[index] <= 0;
}

void SkillSet::startCooldown(int index, int turns) {
    if (index >= 0 && index < getCount()) {
        cooldowns[index] = turns;
    }
}

void SkillSet::tickCooldowns() {
    for (int& remaining : cooldowns) {
        if (remaining > 0) {
            remaining = remaining - 1;
        }
    }
}

int SkillSet::getUpgradeCount(int index) const {
    return index >= 0 && index < getCount() ? upgradeCounts[index] : 0;
}

int SkillSet::getCooldown(int index) const {
    return index >= 0 && index < getCount() ? cooldowns[index] : 0;
}

void SkillSet::resetCooldowns() {
    for (int& remaining : cooldowns) {
        remaining = 0;
    }
}