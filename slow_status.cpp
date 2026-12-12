#include "slow_status.h"

SlowStatus::SlowStatus(int turnsCount, bool fresh)
    : turns(turnsCount > 0 ? turnsCount : 1), isFresh(fresh) {}

std::string SlowStatus::getName() const {
    return "Slow";
}

bool SlowStatus::isExpired() const {
    return turns <= 0;
}

void SlowStatus::stack(const InterfaceStatus& other) {
    const SlowStatus* otherSlow = dynamic_cast<const SlowStatus*>(&other);
    if (otherSlow != nullptr) {
        turns = turns + otherSlow->turns;
    }
}

std::unique_ptr<InterfaceStatus> SlowStatus::clone() const {
    return std::make_unique<SlowStatus>(*this);
}

void SlowStatus::onTurnEnd() {
    if (isFresh) {
        isFresh = false;
        return;
    }
    turns = turns - 1;
}

bool SlowStatus::preventMove() const {
    return true;
}

std::string SlowStatus::serialize() const {
    return "Slow " + std::to_string(turns) + " " + std::to_string(isFresh ? 1 : 0);
}