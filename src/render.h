#pragma once
#include <string>
#include <vector>
#include "game_session.h"
#include "render_style.h"
#include "view_mode.h"

class Render {
public:
    explicit Render(const RenderStyle& renderStyle);

    void switchViewMode();
    void draw(const GameSession& session, const std::string& controlsHint, const std::string& notice) const;
    void drawOptionsMenu(const std::string& title, const std::vector<std::string>& options, int selectedIndex,
        const std::string& controlsHint, const std::string& notice) const;

private:
    ViewMode viewMode;
    RenderStyle style;

    std::string getLabel(const Robot& robot) const;
    void describeCell(int x, int y, const GameRules& rules, std::string& text, std::string& color) const;
    std::string colorize(const std::string& text, const std::string& color) const;
    std::string getViewModeName() const;
    std::string joinOrDash(const std::vector<std::string>& parts) const;
    std::vector<std::string> buildRobotRow(const Robot& robot, bool isPlayer) const;
    void printTable(const std::vector<std::vector<std::string>>& rows) const;
    void printField(const GameSession& session) const;
    void printOptions(const std::string& title, const std::vector<std::string>& options, int selectedIndex) const;
    void printLines(const std::vector<std::string>& lines) const;
};