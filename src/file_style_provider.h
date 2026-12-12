#pragma once
#include <string>
#include "cell_kind.h"
#include "render_style.h"
#include "view_mode.h"

class FileStyleProvider {
public:
    explicit FileStyleProvider(const std::string& stylePath);

    RenderStyle createStyle() const;
    std::string getNotice() const;

private:
    RenderStyle style;
    std::string notice;

    bool parseMode(const std::string& name, std::vector<ViewMode>& modes) const;
    bool parseKind(const std::string& name, CellKind& kind) const;
    bool parseColor(const std::string& name, std::string& colorCode) const;
    bool readFile(const std::string& path, RenderStyle& result, std::string& errorMessage) const;
};