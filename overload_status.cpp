#include "overload_status.h"

OverloadStatus::OverloadStatus() : isConsumed(false) {}

std::string OverloadStatus::getName() const {
    return "Overload";
}

bool OverloadStatus::isExpired() const {
    return isConsumed;
}

void OverloadStatus::stack(const InterfaceStatus& other) {
}

std::unique_ptr<InterfaceStatus> OverloadStatus::clone() const {
    return std::make_unique<OverloadStatus>(*this);
}

void OverloadStatus::onSkillAttempt() {
    isConsumed = true;
}

bool OverloadStatus::preventSkill() const {
    return true;
}

std::string OverloadStatus::serialize() const {
    return "Overload";
}