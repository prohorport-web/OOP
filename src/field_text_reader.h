#pragma once
#include <memory>
#include "field.h"
#include "text_line.h"
#include "vectors.h"

class FieldTextReader {
public:
    bool readLine(TextLine& line);
    bool hasField() const;
    Vectors readPosition(TextLine& line) const;
    Field takeField();

private:
    std::unique_ptr<Field> field;
};