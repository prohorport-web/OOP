#pragma once
#include <string>
#include <vector>
#include "robot.h"
#include "skill_factory.h"

class SkillMenu {
public:
    std::vector<std::string> getStartingSkillOptions() const;
    void applyStartingSkill(Robot& player, int optionIndex) const;

    std::vector<std::string> getSkillOptions(const Robot& player) const;

    std::vector<std::string> getRewardOptions(const Robot& player) const;
    void applyReward(Robot& player, int optionIndex) const;

private:
    SkillFactory skillFactory;

    std::string formatSkill(const InterfaceSkill& skill) const;
    std::vector<SkillType> getMissingSkillTypes(const Robot& player) const;
};