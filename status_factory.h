#pragma once
#include <memory>
#include <string>
#include "status_interface.h"

class StatusFactory {
public:
    std::unique_ptr<InterfaceStatus> createFromText(const std::string& text) const;
    std::unique_ptr<InterfaceStatus> createRandomStatus() const;
};