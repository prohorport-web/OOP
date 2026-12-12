#pragma once
#include <string>

class CellAppearance {
public:
    CellAppearance();
    CellAppearance(const std::string& cellSymbol, const std::string& cellColor);

    std::string getSymbol() const;
    std::string getColor() const;
    void setSymbol(const std::string& newSymbol);
    void setColor(const std::string& newColor);

private:
    std::string symbol;
    std::string color;
};