#pragma once
#include <memory>
#include <string>

class Robot;

class InterfaceStatus {
public:
    virtual ~InterfaceStatus() = default;
    virtual std::string getName() const = 0;
    virtual bool isExpired() const = 0;
    virtual void stack(const InterfaceStatus& other) = 0;
    virtual std::unique_ptr<InterfaceStatus> clone() const = 0;
    virtual std::string serialize() const = 0;

    virtual void onTurnStart(Robot& target) {}
    virtual void onTurnEnd() {}
    virtual void onSkillAttempt() {}
    virtual bool preventMove() const {
        return false;
    }
    virtual bool preventSkill() const {
        return false;
    }
    virtual int absorbDamage(int incomingDamage) {
        return incomingDamage;
    }
};