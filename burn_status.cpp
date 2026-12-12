#include "burn_status.h"
#include <algorithm>
#include "robot.h"

BurnStatus::BurnStatus(int turnsCount, int damage)
    : turns(std::max(turnsCount, 1)), damagePerTurn(std::max(damage, 0)) {}

std::string BurnStatus::getName() const {
    return "Burn";
}

bool BurnStatus::isExpired() const {
    return turns <= 0;
}

void BurnStatus::stack(const InterfaceStatus& other) {
    const BurnStatus* otherBurn = dynamic_cast<const BurnStatus*>(&other);
    if (otherBurn != nullptr) {
        turns = turns + otherBurn->turns;
    }
}

std::unique_ptr<InterfaceStatus> BurnStatus::clone() const {
    return std::make_unique<BurnStatus>(*this);
}

void BurnStatus::onTurnStart(Robot& target) {
    target.takeDamage(damagePerTurn);
    turns = turns - 1;
}

std::string BurnStatus::serialize() const {
    return "Burn " + std::to_string(turns) + " " + std::to_string(damagePerTurn);
}