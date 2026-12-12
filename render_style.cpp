#include "render_style.h"

namespace {
    const char* ENEMY_COLOR = "1;97;41";
    const char* WALL_COLOR = "30;47";
    const char* STATUS_COLOR = "30;43";
}

RenderStyle::RenderStyle() {
    for (ViewMode mode : getAllModes()) {
        setAppearance(mode, CellKind::Player, CellAppearance("", ""));
        setAppearance(mode, CellKind::Ally, CellAppearance("", ""));
        setAppearance(mode, CellKind::Enemy, CellAppearance("", mode == ViewMode::HighlightEnemies ? ENEMY_COLOR : ""));
        setAppearance(mode, CellKind::Wall, CellAppearance("#", mode == ViewMode::HighlightWalls ? WALL_COLOR : ""));
        setAppearance(mode, CellKind::StatusCell, CellAppearance("*", mode == ViewMode::HighlightStatusCells ? STATUS_COLOR : ""));
        setAppearance(mode, CellKind::Empty, CellAppearance(".", ""));
    }
}

CellAppearance RenderStyle::getAppearance(ViewMode mode, CellKind kind) const {
    return appearances.at({ mode, kind });
}

void RenderStyle::setAppearance(ViewMode mode, CellKind kind, const CellAppearance& appearance) {
    appearances[{ mode, kind }] = appearance;
}

std::vector<ViewMode> RenderStyle::getAllModes() const {
    return { ViewMode::Standard, ViewMode::HighlightEnemies, ViewMode::HighlightWalls, ViewMode::HighlightStatusCells };
}