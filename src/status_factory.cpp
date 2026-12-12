#include "status_factory.h"
#include <cstdlib>
#include <sstream>
#include "burn_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"

std::unique_ptr<InterfaceStatus> StatusFactory::createFromText(const std::string& text) const {
    std::istringstream stream(text);
    std::string name;
    stream >> name;

    std::unique_ptr<InterfaceStatus> status;
    int first = 0;
    int second = 0;
    if (name == "Overload") {
        status = std::make_unique<OverloadStatus>();
    }
    else if (name == "Slow" && (stream >> first >> second) && first > 0) {
        status = std::make_unique<SlowStatus>(first, second != 0);
    }
    else if (name == "Burn" && (stream >> first >> second) && first > 0 && second >= 0) {
        status = std::make_unique<BurnStatus>(first, second);
    }
    else if (name == "Shield" && (stream >> first) && first > 0) {
        status = std::make_unique<ShieldStatus>(first);
    }

    std::string extra;
    if (status == nullptr || (stream >> extra)) {
        return nullptr;
    }
    return status;
}

std::unique_ptr<InterfaceStatus> StatusFactory::createRandomStatus() const {
    switch (std::rand() % 4) {
    case 0:
        return std::make_unique<SlowStatus>(1);
    case 1:
        return std::make_unique<OverloadStatus>();
    case 2:
        return std::make_unique<BurnStatus>(3, 5);
    default:
        return std::make_unique<ShieldStatus>(20);
    }
}