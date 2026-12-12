#pragma once
#include <string>
#include <vector>
#include "change_notification.h"
#include "command_type.h"
#include "game_phase.h"
#include "game_rules.h"
#include "level.h"
#include "logger_interface.h"
#include "menu_selection.h"
#include "robot_mover.h"
#include "round_processor.h"
#include "skill_menu.h"
#include "vectors.h"

class GameSession {
public:
    GameSession(GameRules&& initialRules, bool needsStartingSkill, InterfaceLogger& gameLogger);

    void execute(CommandType command);

    void startNextLevel(Level&& nextLevel);
    void markVictory();
    void replaceRules(GameRules&& loadedRules);

    const GameRules& getRules() const;
    GamePhase getPhase() const;
    std::vector<std::string> getMenuOptions() const;
    int getMenuIndex() const;
    Vectors getTargetCursor() const;
    const std::vector<std::string>& getMessages() const;

private:
    GameRules rules;
    GamePhase phase;
    MenuSelection menuSelection;
    int chosenSkillIndex;
    Vectors targetCursor;
    std::vector<std::string> messages;
    ChangeNotification notification;
    RoundProcessor roundProcessor;
    RobotMover mover;
    SkillMenu skillMenu;
    InterfaceLogger* logger;

    Vectors getDirection(CommandType command) const;
    void moveMenuSelection(CommandType command, int optionsCount);
    void addError(const std::string& text);
    void logInfo(const std::string& text);
    void rememberRobots();
    void reportChanges();

    void executeStartingSkillMenu(CommandType command);
    void executePlayerTurn(CommandType command);
    void executeSkillMenu(CommandType command);
    void executeTargeting(CommandType command);
    void executeRewardMenu(CommandType command);

    bool movePlayer(Vectors direction);
    bool interactWith(Robot& other);
    void useChosenSkill(Vectors target);

    void endPlayerTurn();
    void beginPlayerTurn();
    void updatePhase();
};