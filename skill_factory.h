#pragma once
#include <memory>
#include <string>
#include <vector>
#include "skill_interface.h"
#include "skill_type.h"

class SkillFactory {
public:
    std::unique_ptr<InterfaceSkill> create(SkillType type) const;
    std::vector<SkillType> getAllTypes() const;
    std::string getTypeText(SkillType type) const;
    bool parseTypeText(const std::string& text, SkillType& type) const;
    std::unique_ptr<InterfaceSkill> createRandomEnemySkill() const;
};