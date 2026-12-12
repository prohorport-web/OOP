#pragma once
#include <memory>
#include <string>
#include "game_interface.h"
#include "game_loader.h"
#include "game_saver.h"
#include "input.h"
#include "main_menu.h"
#include "render.h"

template <typename Visualization>
class Application {
public:
    Application(InterfaceGame& gameToRun, const Visualization& visualization,
        const std::string& controlsFilePath, const std::string& saveFile)
        : game(gameToRun),
        input(controlsFilePath),
        render(visualization.createStyle()),
        saveFilePath(saveFile),
        isRunning(true),
        isInMenu(true) {
        notice = input.getConfigNotice() + visualization.getNotice();
        if (notice.empty() == false) {
            game.getLogger().log(LogLevel::ProgramError, notice);
        }
    }

    void run() {
        game.getLogger().log(LogLevel::ProgramInfo, "Application started");
        while (isRunning && input.isInputClosed() == false) {
            if (isInMenu == false) {
                runGameStep();
            }
            else {
                runMenuStep();
            }
        }
        game.getLogger().log(LogLevel::ProgramInfo, "Application finished");
    }

private:
    InterfaceGame& game;
    Input input;
    Render render;
    MainMenu menu;
    GameSaver saver;
    GameLoader loader;
    std::string saveFilePath;
    std::string notice;
    bool isRunning;
    bool isInMenu;

    void runMenuStep() {
        render.drawOptionsMenu("MENU", menu.getOptionTexts(), menu.getSelectedIndex(), input.describeControls(), notice);
        notice.clear();

        switch (input.readCommand()) {
        case CommandType::MoveUp:
            menu.moveUp();
            break;
        case CommandType::MoveDown:
            menu.moveDown();
            break;
        case CommandType::Confirm:
            handleMenuAction(menu.getSelectedAction());
            break;
        default:
            break;
        }
    }

    void runGameStep() {
        render.draw(game.getSession(), input.describeControls(), notice);
        notice.clear();
        CommandType command = input.readCommand();

        if (game.isFinished()) {
            if (command == CommandType::Confirm || command == CommandType::OpenMenu) {
                returnToMenu(false);
            }
            return;
        }

        switch (command) {
        case CommandType::Save:
            saveGame();
            break;
        case CommandType::Load:
            loadGame();
            break;
        case CommandType::OpenMenu:
            returnToMenu(true);
            break;
        case CommandType::SwitchView:
            render.switchViewMode();
            break;
        case CommandType::Unknown:
            notice = "Unknown key.";
            break;
        default:
            game.execute(command);
            break;
        }
    }

    void handleMenuAction(MenuAction action) {
        switch (action) {
        case MenuAction::NewGame:
            startNewGame();
            break;
        case MenuAction::LoadGame:
            loadGame();
            break;
        case MenuAction::Continue:
            isInMenu = false;
            break;
        case MenuAction::Quit:
            isRunning = false;
            break;
        }
    }

    void startNewGame() {
        game.startNewGame();
        isInMenu = false;
        menu.setContinueAvailable(true);
    }

    void saveGame() {
        if (game.getSession().getPhase() != GamePhase::PlayerTurn) {
            notice = "You can save only when you can act (during your turn).";
            game.getLogger().log(LogLevel::ProgramError, "Save refused: the player cannot act now");
            return;
        }
        std::string errorMessage;
        if (saver.save(game.getSession().getRules(), saveFilePath, errorMessage)) {
            notice = "Game saved.";
            game.getLogger().log(LogLevel::ProgramInfo, "Game saved to " + saveFilePath);
        }
        else {
            notice = "Cannot save: " + errorMessage;
            game.getLogger().log(LogLevel::ProgramError, "Save failed: " + errorMessage);
        }
    }

    void loadGame() {
        game.getLogger().log(LogLevel::ProgramInfo, "Trying to load the game from " + saveFilePath);
        std::string errorMessage;
        std::unique_ptr<GameRules> loadedRules = loader.load(saveFilePath, errorMessage);
        if (loadedRules == nullptr || game.loadRules(std::move(loadedRules), errorMessage) == false) {
            notice = "Cannot load the game: " + errorMessage;
            game.getLogger().log(LogLevel::ProgramError, "Load failed: " + errorMessage);
            return;
        }
        notice = "Game loaded.";
        game.getLogger().log(LogLevel::ProgramInfo, "Game loaded from " + saveFilePath);
        isInMenu = false;
        menu.setContinueAvailable(true);
    }

    void returnToMenu(bool canContinue) {
        game.getLogger().log(LogLevel::ProgramInfo, "Return to the main menu");
        isInMenu = true;
        menu.setContinueAvailable(canContinue);
    }
};