#include "render.h"
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace {
    const std::string CURSOR_COLOR = "30;46";
    const int CELL_WIDTH = 3;
}

Render::Render(const RenderStyle& renderStyle) : viewMode(ViewMode::Standard), style(renderStyle) {
    std::system("color");
}

void Render::switchViewMode() {
    switch (viewMode) {
    case ViewMode::Standard:
        viewMode = ViewMode::HighlightEnemies;
        break;
    case ViewMode::HighlightEnemies:
        viewMode = ViewMode::HighlightWalls;
        break;
    case ViewMode::HighlightWalls:
        viewMode = ViewMode::HighlightStatusCells;
        break;
    default:
        viewMode = ViewMode::Standard;
        break;
    }
}

std::string Render::getViewModeName() const {
    switch (viewMode) {
    case ViewMode::HighlightEnemies:
        return "enemies";
    case ViewMode::HighlightWalls:
        return "walls";
    case ViewMode::HighlightStatusCells:
        return "status cells";
    default:
        return "standard";
    }
}

std::string Render::getLabel(const Robot& robot) const {
    return robot.getName().substr(0, 2);
}

std::string Render::colorize(const std::string& text, const std::string& color) const {
    if (color.empty()) {
        return text;
    }
    return "\033[" + color + "m" + text + "\033[0m";
}

void Render::describeCell(int x, int y, const GameRules& rules, std::string& text, std::string& color) const {
    Vectors cellPosition(x, y);
    CellKind kind = CellKind::Empty;
    std::string robotLabel;

    if (rules.getPlayer().getPosition().ifCordinatesAreEqual(cellPosition)) {
        kind = CellKind::Player;
        robotLabel = getLabel(rules.getPlayer());
    }
    else if (rules.getAlly().isAlive() && rules.getAlly().getPosition().ifCordinatesAreEqual(cellPosition)) {
        kind = CellKind::Ally;
        robotLabel = getLabel(rules.getAlly());
    }
    else if (rules.getField().getCell(x, y).getIfCellPassable() == false) {
        kind = CellKind::Wall;
    }
    else if (rules.getField().getCell(x, y).getStatusesCount() > 0) {
        kind = CellKind::StatusCell;
    }

    for (const Robot& enemy : rules.getEnemies()) {
        if (enemy.isAlive() && enemy.getPosition().ifCordinatesAreEqual(cellPosition)
            && kind != CellKind::Player && kind != CellKind::Ally) {
            kind = CellKind::Enemy;
            robotLabel = getLabel(enemy);
        }
    }

    CellAppearance appearance = style.getAppearance(viewMode, kind);
    text = appearance.getSymbol().empty() ? robotLabel : appearance.getSymbol();
    color = appearance.getColor();
}

std::string Render::joinOrDash(const std::vector<std::string>& parts) const {
    if (parts.empty()) {
        return "-";
    }
    std::string joined;
    for (size_t i = 0; i < parts.size(); i++) {
        joined = joined + (i > 0 ? ", " : "") + parts[i];
    }
    return joined;
}

std::vector<std::string> Render::buildRobotRow(const Robot& robot, bool isPlayer) const {
    std::vector<std::string> skillTexts;
    for (int i = 0; i < robot.getSkillSet().getCount(); i++) {
        const InterfaceSkill* skill = robot.getSkillSet().get(i);
        skillTexts.push_back(skill->getName() + "(" + std::to_string(skill->getEnergyCost()) + ")");
    }

    return {
        getLabel(robot) + " " + robot.getName(),
        std::to_string(robot.getHealth()) + "/" + std::to_string(robot.getMaxHealth()),
        std::to_string(robot.getEnergy()) + "/" + std::to_string(robot.getMaxEnergy()),
        isPlayer ? std::to_string(robot.getCurrentExp()) + "/" + std::to_string(robot.getExpToNextRank()) : "-",
        joinOrDash(skillTexts),
        joinOrDash(robot.getStatusNames())
    };
}

void Render::printTable(const std::vector<std::vector<std::string>>& rows) const {
    std::vector<size_t> widths(rows[0].size(), 0);
    for (const std::vector<std::string>& row : rows) {
        for (size_t column = 0; column < row.size(); column++) {
            widths[column] = std::max(widths[column], row[column].length());
        }
    }

    for (const std::vector<std::string>& row : rows) {
        for (size_t column = 0; column < row.size(); column++) {
            bool isLast = column + 1 == row.size();
            std::cout << row[column] << (isLast ? "" : std::string(widths[column] - row[column].length() + 2, ' '));
        }
        std::cout << "\n";
    }
}

void Render::printField(const GameSession& session) const {
    const GameRules& rules = session.getRules();
    const Field& field = rules.getField();
    bool isTargeting = session.getPhase() == GamePhase::Targeting;

    std::cout << "\nLevel " << rules.getLevelNumber() << "\n   ";
    for (int x = 0; x < field.getWidth(); x++) {
        std::cout << std::left << std::setw(CELL_WIDTH) << x;
    }
    std::cout << "\n";

    for (int y = 0; y < field.getHeight(); y++) {
        std::cout << std::right << std::setw(2) << y << " ";
        for (int x = 0; x < field.getWidth(); x++) {
            std::string text;
            std::string color;
            describeCell(x, y, rules, text, color);
            if (isTargeting && session.getTargetCursor().ifCordinatesAreEqual(Vectors(x, y))) {
                color = CURSOR_COLOR;
            }
            std::cout << colorize(text, color) << std::string(CELL_WIDTH - text.length(), ' ');
        }
        std::cout << "\n";
    }
}

void Render::printOptions(const std::string& title, const std::vector<std::string>& options, int selectedIndex) const {
    std::cout << title << "\n";
    for (int i = 0; i < (int)options.size(); i++) {
        std::cout << (i == selectedIndex ? "  > " : "    ") << options[i] << "\n";
    }
}

void Render::printLines(const std::vector<std::string>& lines) const {
    for (const std::string& line : lines) {
        std::cout << line << "\n";
    }
}

void Render::draw(const GameSession& session, const std::string& controlsHint, const std::string& notice) const {
    const GameRules& rules = session.getRules();
    printField(session);

    std::vector<std::vector<std::string>> rows = { { "Robot", "HP", "EN", "XP", "Skills", "Status" } };
    rows.push_back(buildRobotRow(rules.getPlayer(), true));
    if (rules.getAlly().isAlive()) {
        rows.push_back(buildRobotRow(rules.getAlly(), false));
    }
    for (const Robot& enemy : rules.getEnemies()) {
        if (enemy.isAlive()) {
            rows.push_back(buildRobotRow(enemy, false));
        }
    }
    std::cout << "\n";
    printTable(rows);

    printLines(session.getMessages());

    switch (session.getPhase()) {
    case GamePhase::ChoosingStartSkill:
        printOptions("Choose your starting skill:", session.getMenuOptions(), session.getMenuIndex());
        break;
    case GamePhase::ChoosingSkill:
        printOptions("Choose a skill:", session.getMenuOptions(), session.getMenuIndex());
        break;
    case GamePhase::ChoosingReward:
        printOptions("Rank up! Choose a reward:", session.getMenuOptions(), session.getMenuIndex());
        break;
    case GamePhase::Targeting:
        std::cout << "Choose a target cell with the move keys, then confirm.\n";
        break;
    case GamePhase::GameOver:
        std::cout << "Defeat! The player is dead. Press the confirm key to return to the menu.\n";
        break;
    case GamePhase::Victory:
        std::cout << "Victory! All levels are completed. Press the confirm key to return to the menu.\n";
        break;
    default:
        break;
    }

    if (notice.empty() == false) {
        std::cout << notice << "\n";
    }
    std::cout << controlsHint << " (view: " << getViewModeName() << ")\n";
}

void Render::drawOptionsMenu(const std::string& title, const std::vector<std::string>& options, int selectedIndex,
    const std::string& controlsHint, const std::string& notice) const {
    std::cout << "\n=== " << title << " ===\n";
    printOptions("", options, selectedIndex);
    if (notice.empty() == false) {
        std::cout << notice << "\n";
    }
    std::cout << controlsHint << "\n";
}