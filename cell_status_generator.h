#pragma once
#include <memory>
#include "field.h"
#include "status_factory.h"
#include "status_interface.h"

class CellStatusGenerator {
public:
    void fillField(Field& field, int levelNumber) const;

private:
    StatusFactory statusFactory;

    int rollStatusCount(int levelNumber) const;
};