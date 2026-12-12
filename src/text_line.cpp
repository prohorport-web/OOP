#include "text_line.h"
#include <stdexcept>

TextLine::TextLine(const std::string& text) : stream(text) {
    stream >> keyword;
}

const std::string& TextLine::getKeyword() const {
    return keyword;
}

int TextLine::readInt(const std::string& valueName) {
    int value;
    if (!(stream >> value)) {
        throw std::runtime_error("expected a number: " + valueName);
    }
    return value;
}

std::string TextLine::readWord(const std::string& valueName) {
    std::string word;
    if (!(stream >> word)) {
        throw std::runtime_error("expected a value: " + valueName);
    }
    return word;
}

std::string TextLine::readRest() {
    std::string rest;
    std::getline(stream, rest);
    size_t start = rest.find_first_not_of(' ');
    return start == std::string::npos ? "" : rest.substr(start);
}

void TextLine::ensureEnd() {
    std::string extra;
    if (stream >> extra) {
        throw std::runtime_error("unexpected extra data: " + extra);
    }
}