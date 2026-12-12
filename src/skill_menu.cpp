#include "skill_menu.h"

std::string SkillMenu::formatSkill(const InterfaceSkill& skill) const {
    return skill.getName() + " (energy " + std::to_string(skill.getEnergyCost()) + ")";
}

std::vector<SkillType> SkillMenu::getMissingSkillTypes(const Robot& player) const {
    std::vector<SkillType> missing;
    for (SkillType type : skillFactory.getAllTypes()) {
        if (player.getSkillSet().contains(type) == false) {
            missing.push_back(type);
        }
    }
    return missing;
}

std::vector<std::string> SkillMenu::getStartingSkillOptions() const {
    std::vector<std::string> options;
    for (SkillType type : skillFactory.getAllTypes()) {
        options.push_back(formatSkill(*skillFactory.create(type)));
    }
    return options;
}

void SkillMenu::applyStartingSkill(Robot& player, int optionIndex) const {
    player.getSkillSet().add(skillFactory.create(skillFactory.getAllTypes()[optionIndex]));
}

std::vector<std::string> SkillMenu::getSkillOptions(const Robot& player) const {
    std::vector<std::string> options;
    for (int i = 0; i < player.getSkillSet().getCount(); i++) {
        options.push_back(formatSkill(*player.getSkillSet().get(i)));
    }
    return options;
}

std::vector<std::string> SkillMenu::getRewardOptions(const Robot& player) const {
    std::vector<std::string> options;
    const SkillSet& skills = player.getSkillSet();
    for (int i = 0; i < skills.getCount(); i++) {
        options.push_back("Upgrade " + skills.get(i)->getName() + ": " + skills.get(i)->getUpgradeDescription());
    }
    for (SkillType type : getMissingSkillTypes(player)) {
        options.push_back("Learn " + formatSkill(*skillFactory.create(type)));
    }
    return options;
}

void SkillMenu::applyReward(Robot& player, int optionIndex) const {
    SkillSet& skills = player.getSkillSet();
    if (optionIndex < skills.getCount()) {
        skills.upgrade(optionIndex);
    }
    else {
        skills.add(skillFactory.create(getMissingSkillTypes(player)[optionIndex - skills.getCount()]));
    }
}