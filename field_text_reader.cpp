#include "field_text_reader.h"
#include <stdexcept>
#include "status_factory.h"

bool FieldTextReader::readLine(TextLine& line) {
    const std::string& keyword = line.getKeyword();
    if (keyword == "FIELD") {
        if (field != nullptr) {
            throw std::runtime_error("FIELD is repeated");
        }
        int width = line.readInt("width");
        int height = line.readInt("height");
        field = std::make_unique<Field>(width, height);
        return true;
    }
    if (keyword == "WALL") {
        Vectors position = readPosition(line);
        field->getCell(position.get_x(), position.get_y()).setCellPassable(false);
        return true;
    }
    if (keyword == "CELLSTATUS") {
        Vectors position = readPosition(line);
        std::unique_ptr<InterfaceStatus> status = StatusFactory().createFromText(line.readRest());
        if (status == nullptr || field->getCell(position.get_x(), position.get_y()).addStatus(std::move(status)) == false) {
            throw std::runtime_error("incorrect cell status (or more than two statuses)");
        }
        return true;
    }
    return false;
}

bool FieldTextReader::hasField() const {
    return field != nullptr;
}

Vectors FieldTextReader::readPosition(TextLine& line) const {
    if (field == nullptr) {
        throw std::runtime_error("FIELD must come before this line");
    }
    int x = line.readInt("x");
    int y = line.readInt("y");
    if (field->isOnBoard(x, y) == false) {
        throw std::runtime_error("cell is outside of the field");
    }
    return Vectors(x, y);
}

Field FieldTextReader::takeField() {
    Field result = std::move(*field);
    field.reset();
    return result;
}