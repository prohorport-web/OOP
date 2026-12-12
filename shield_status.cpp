#include "shield_status.h"
#include <algorithm>

ShieldStatus::ShieldStatus(int amount) : shieldAmount(std::max(amount, 0)) {}

std::string ShieldStatus::getName() const {
    return "Shield";
}

bool ShieldStatus::isExpired() const {
    return shieldAmount <= 0;
}

void ShieldStatus::stack(const InterfaceStatus& other) {
    const ShieldStatus* otherShield = dynamic_cast<const ShieldStatus*>(&other);
    if (otherShield != nullptr) {
        shieldAmount = shieldAmount + otherShield->shieldAmount;
    }
}

std::unique_ptr<InterfaceStatus> ShieldStatus::clone() const {
    return std::make_unique<ShieldStatus>(*this);
}

int ShieldStatus::absorbDamage(int incomingDamage) {
    int absorbed = std::min(shieldAmount, incomingDamage);
    shieldAmount = shieldAmount - absorbed;
    return incomingDamage - absorbed;
}

std::string ShieldStatus::serialize() const {
    return "Shield " + std::to_string(shieldAmount);
}