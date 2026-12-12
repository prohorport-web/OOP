#pragma once
#include "status_interface.h"

class SlowStatus : public InterfaceStatus {
public:
    explicit SlowStatus(int turnsCount = 1, bool fresh = true);
    std::string getName() const override;
    bool isExpired() const override;
    void stack(const InterfaceStatus& other) override;
    std::unique_ptr<InterfaceStatus> clone() const override;
    std::string serialize() const override;

    void onTurnEnd() override;
    bool preventMove() const override;

private:
    int turns;
    bool isFresh;
};