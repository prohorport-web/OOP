#pragma once
#include <sstream>
#include <string>

class TextLine {
public:
    explicit TextLine(const std::string& text);

    const std::string& getKeyword() const;
    int readInt(const std::string& valueName);
    std::string readWord(const std::string& valueName);
    std::string readRest();
    void ensureEnd();

private:
    std::istringstream stream;
    std::string keyword;
};