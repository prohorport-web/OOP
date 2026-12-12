#pragma once
#include "status_interface.h"

class ShieldStatus : public InterfaceStatus {
public:
    explicit ShieldStatus(int amount = 20);
    std::string getName() const override;
    bool isExpired() const override;
    void stack(const InterfaceStatus& other) override;
    std::unique_ptr<InterfaceStatus> clone() const override;
    std::string serialize() const override;

    int absorbDamage(int incomingDamage) override;

private:
    int shieldAmount;
};