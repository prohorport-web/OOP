#pragma once
#include <string>
#include "render_style.h"

class DefaultStyleProvider {
public:
    RenderStyle createStyle() const;
    std::string getNotice() const;
};