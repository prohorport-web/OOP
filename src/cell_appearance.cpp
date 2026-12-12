#include "cell_appearance.h"

CellAppearance::CellAppearance() {}

CellAppearance::CellAppearance(const std::string& cellSymbol, const std::string& cellColor)
    : symbol(cellSymbol), color(cellColor) {}

std::string CellAppearance::getSymbol() const {
    return symbol;
}

std::string CellAppearance::getColor() const {
    return color;
}

void CellAppearance::setSymbol(const std::string& newSymbol) {
    symbol = newSymbol;
}

void CellAppearance::setColor(const std::string& newColor) {
    color = newColor;
}