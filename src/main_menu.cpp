#include "main_menu.h"

MainMenu::MainMenu() {
    setContinueAvailable(false);
}

void MainMenu::setContinueAvailable(bool isAvailable) {
    actions.clear();
    if (isAvailable) {
        actions.push_back(MenuAction::Continue);
    }
    actions.push_back(MenuAction::NewGame);
    actions.push_back(MenuAction::LoadGame);
    actions.push_back(MenuAction::Quit);
    selection.reset();
}

void MainMenu::moveUp() {
    selection.moveUp((int)actions.size());
}

void MainMenu::moveDown() {
    selection.moveDown((int)actions.size());
}

MenuAction MainMenu::getSelectedAction() const {
    return actions[selection.getSelectedIndex()];
}

std::vector<std::string> MainMenu::getOptionTexts() const {
    std::vector<std::string> texts;
    for (MenuAction action : actions) {
        switch (action) {
        case MenuAction::Continue:
            texts.push_back("Continue");
            break;
        case MenuAction::NewGame:
            texts.push_back("New game");
            break;
        case MenuAction::LoadGame:
            texts.push_back("Load game");
            break;
        case MenuAction::Quit:
            texts.push_back("Quit");
            break;
        }
    }
    return texts;
}

int MainMenu::getSelectedIndex() const {
    return selection.getSelectedIndex();
}