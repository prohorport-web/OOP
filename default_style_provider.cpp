#include "default_style_provider.h"

RenderStyle DefaultStyleProvider::createStyle() const {
    return RenderStyle();
}

std::string DefaultStyleProvider::getNotice() const {
    return "";
}