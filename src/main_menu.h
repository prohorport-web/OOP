#pragma once
#include <string>
#include <vector>
#include "menu_action.h"
#include "menu_selection.h"

class MainMenu {
public:
    MainMenu();

    void setContinueAvailable(bool isAvailable);
    void moveUp();
    void moveDown();
    MenuAction getSelectedAction() const;
    std::vector<std::string> getOptionTexts() const;
    int getSelectedIndex() const;

private:
    std::vector<MenuAction> actions;
    MenuSelection selection;
};