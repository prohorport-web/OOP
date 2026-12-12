#pragma once
#include <map>
#include <utility>
#include <vector>
#include "cell_appearance.h"
#include "cell_kind.h"
#include "view_mode.h"

class RenderStyle {
public:
    RenderStyle();

    CellAppearance getAppearance(ViewMode mode, CellKind kind) const;
    void setAppearance(ViewMode mode, CellKind kind, const CellAppearance& appearance);
    std::vector<ViewMode> getAllModes() const;

private:
    std::map<std::pair<ViewMode, CellKind>, CellAppearance> appearances;
};