#include "file_style_provider.h"
#include <fstream>
#include <sstream>

FileStyleProvider::FileStyleProvider(const std::string& stylePath) {
    RenderStyle loadedStyle;
    std::string errorMessage;
    if (readFile(stylePath, loadedStyle, errorMessage)) {
        style = loadedStyle;
    }
    else {
        notice = "Style file is not used (" + errorMessage + "). Standard view is set.";
    }
}

RenderStyle FileStyleProvider::createStyle() const {
    return style;
}

std::string FileStyleProvider::getNotice() const {
    return notice;
}

bool FileStyleProvider::parseMode(const std::string& name, std::vector<ViewMode>& modes) const {
    modes.clear();
    if (name == "All") {
        modes = style.getAllModes();
    }
    else if (name == "Standard") {
        modes.push_back(ViewMode::Standard);
    }
    else if (name == "HighlightEnemies") {
        modes.push_back(ViewMode::HighlightEnemies);
    }
    else if (name == "HighlightWalls") {
        modes.push_back(ViewMode::HighlightWalls);
    }
    else if (name == "HighlightStatusCells") {
        modes.push_back(ViewMode::HighlightStatusCells);
    }
    return modes.empty() == false;
}

bool FileStyleProvider::parseKind(const std::string& name, CellKind& kind) const {
    const std::pair<std::string, CellKind> kinds[] = {
        { "Player", CellKind::Player }, { "Ally", CellKind::Ally }, { "Enemy", CellKind::Enemy },
        { "Wall", CellKind::Wall }, { "StatusCell", CellKind::StatusCell }, { "Empty", CellKind::Empty }
    };
    for (const std::pair<std::string, CellKind>& candidate : kinds) {
        if (candidate.first == name) {
            kind = candidate.second;
            return true;
        }
    }
    return false;
}

bool FileStyleProvider::parseColor(const std::string& name, std::string& colorCode) const {
    const std::string colorNames[] = { "black", "red", "green", "yellow", "blue", "magenta", "cyan", "white" };
    if (name == "none") {
        colorCode = "";
        return true;
    }
    bool isBackground = name.compare(0, 3, "bg_") == 0;
    std::string baseName = isBackground ? name.substr(3) : name;
    for (int i = 0; i < 8; i++) {
        if (colorNames[i] == baseName) {
            colorCode = std::to_string((isBackground ? 40 : 30) + i);
            return true;
        }
    }
    return false;
}

bool FileStyleProvider::readFile(const std::string& path, RenderStyle& result, std::string& errorMessage) const {
    std::ifstream file(path);
    if (file.is_open() == false) {
        errorMessage = "style file not found: " + path;
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        std::istringstream stream(line);
        std::string modeName, kindName, symbol, colorName;
        if (!(stream >> modeName)) {
            continue;
        }
        std::string where = "line " + std::to_string(lineNumber) + ": ";

        std::vector<ViewMode> modes;
        CellKind kind;
        std::string colorCode;
        if (!(stream >> kindName >> symbol >> colorName)) {
            errorMessage = where + "expected: mode entity symbol color";
            return false;
        }
        if (parseMode(modeName, modes) == false || parseKind(kindName, kind) == false) {
            errorMessage = where + "unknown mode or entity";
            return false;
        }
        if (symbol.length() > 2) {
            errorMessage = where + "symbol must have at most two characters";
            return false;
        }
        bool isDefaultColor = colorName == "default";
        if (isDefaultColor == false && parseColor(colorName, colorCode) == false) {
            errorMessage = where + "unknown color: " + colorName;
            return false;
        }

        for (ViewMode mode : modes) {
            CellAppearance appearance = result.getAppearance(mode, kind);
            if (symbol != "-") {
                appearance.setSymbol(symbol);
            }
            if (isDefaultColor == false) {
                appearance.setColor(colorCode);
            }
            result.setAppearance(mode, kind, appearance);
        }
    }
    return true;
}