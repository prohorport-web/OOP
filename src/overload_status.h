#pragma once
#include "status_interface.h"

class OverloadStatus : public InterfaceStatus {
public:
    OverloadStatus();
    std::string getName() const override;
    bool isExpired() const override;
    void stack(const InterfaceStatus& other) override;
    std::unique_ptr<InterfaceStatus> clone() const override;
    std::string serialize() const override;

    void onSkillAttempt() override;
    bool preventSkill() const override;

private:
    bool isConsumed;
};