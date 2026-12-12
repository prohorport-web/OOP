#include "menu_selection.h"

MenuSelection::MenuSelection() : selectedIndex(0) {}

void MenuSelection::reset() {
    selectedIndex = 0;
}

void MenuSelection::select(int index) {
    selectedIndex = index >= 0 ? index : 0;
}

void MenuSelection::moveUp(int optionsCount) {
    if (optionsCount > 0) {
        selectedIndex = (selectedIndex + optionsCount - 1) % optionsCount;
    }
}

void MenuSelection::moveDown(int optionsCount) {
    if (optionsCount > 0) {
        selectedIndex = (selectedIndex + 1) % optionsCount;
    }
}

int MenuSelection::getSelectedIndex() const {
    return selectedIndex;
}