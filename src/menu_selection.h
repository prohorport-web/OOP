#pragma once

class MenuSelection {
public:
    MenuSelection();

    void reset();
    void select(int index);
    void moveUp(int optionsCount);
    void moveDown(int optionsCount);
    int getSelectedIndex() const;

private:
    int selectedIndex;
};