#pragma once
#include <memory>
#include <vector>
#include "skill_interface.h"

class SkillSet {
public:
    bool add(std::unique_ptr<InterfaceSkill> skill);
    bool contains(SkillType type) const;
    int getCount() const;
    InterfaceSkill* get(int index) const;
    bool upgrade(int index);

    int getUpgradeCount(int index) const;
    int getCooldown(int index) const;
    void resetCooldowns();
    bool isReady(int index) const;
    void startCooldown(int index, int turns);
    void tickCooldowns();

private:
    std::vector<std::unique_ptr<InterfaceSkill>> skills;
    std::vector<int> upgradeCounts;
    std::vector<int> cooldowns;
};