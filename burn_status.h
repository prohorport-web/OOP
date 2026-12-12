#pragma once
#include "status_interface.h"

class BurnStatus : public InterfaceStatus {
public:
    BurnStatus(int turnsCount, int damage);
    std::string getName() const override;
    bool isExpired() const override;
    void stack(const InterfaceStatus& other) override;
    std::unique_ptr<InterfaceStatus> clone() const override;
    std::string serialize() const override;

    void onTurnStart(Robot& target) override;

private:
    int turns;
    int damagePerTurn;
};