#include "game_session.h"

GameSession::GameSession(GameRules&& initialRules, bool needsStartingSkill, InterfaceLogger& gameLogger)
    : rules(std::move(initialRules)),
    phase(needsStartingSkill ? GamePhase::ChoosingStartSkill : GamePhase::PlayerTurn),
    chosenSkillIndex(0),
    logger(&gameLogger) {}

Vectors GameSession::getDirection(CommandType command) const {
    switch (command) {
    case CommandType::MoveUp:
        return Vectors(0, -1);
    case CommandType::MoveDown:
        return Vectors(0, 1);
    case CommandType::MoveLeft:
        return Vectors(-1, 0);
    case CommandType::MoveRight:
        return Vectors(1, 0);
    default:
        return Vectors(0, 0);
    }
}

void GameSession::moveMenuSelection(CommandType command, int optionsCount) {
    if (command == CommandType::MoveUp) {
        menuSelection.moveUp(optionsCount);
    }
    else if (command == CommandType::MoveDown) {
        menuSelection.moveDown(optionsCount);
    }
}

void GameSession::addError(const std::string& text) {
    messages.push_back(text);
    logger->log(LogLevel::GameError, text);
}

void GameSession::logInfo(const std::string& text) {
    logger->log(LogLevel::GameInfo, text);
}

void GameSession::rememberRobots() {
    notification.remember(rules.getAllRobots());
}

void GameSession::reportChanges() {
    for (const std::string& line : notification.report(rules.getAllRobots())) {
        messages.push_back(line);
    }
}

void GameSession::execute(CommandType command) {
    messages.clear();
    switch (phase) {
    case GamePhase::ChoosingStartSkill:
        executeStartingSkillMenu(command);
        break;
    case GamePhase::PlayerTurn:
        executePlayerTurn(command);
        break;
    case GamePhase::ChoosingSkill:
        executeSkillMenu(command);
        break;
    case GamePhase::Targeting:
        executeTargeting(command);
        break;
    case GamePhase::ChoosingReward:
        executeRewardMenu(command);
        break;
    default:
        break;
    }
}

void GameSession::executeStartingSkillMenu(CommandType command) {
    moveMenuSelection(command, (int)skillMenu.getStartingSkillOptions().size());
    if (command == CommandType::Confirm) {
        skillMenu.applyStartingSkill(rules.getPlayer(), menuSelection.getSelectedIndex());
        logInfo(rules.getPlayer().getName() + " chose the starting skill: "
            + rules.getPlayer().getSkillSet().get(0)->getName());
        phase = GamePhase::PlayerTurn;
    }
}

void GameSession::executePlayerTurn(CommandType command) {
    if (command == CommandType::UseSkill) {
        if (rules.getPlayer().getSkillSet().getCount() == 0) {
            addError("You have no skills.");
            return;
        }
        phase = GamePhase::ChoosingSkill;
        menuSelection.reset();
        return;
    }

    Vectors direction = getDirection(command);
    if (direction.get_x() == 0 && direction.get_y() == 0) {
        return;
    }

    rememberRobots();
    bool isTurnEnded = movePlayer(direction);
    reportChanges();
    if (isTurnEnded) {
        endPlayerTurn();
    }
    updatePhase();
}

void GameSession::executeSkillMenu(CommandType command) {
    Robot& player = rules.getPlayer();
    moveMenuSelection(command, player.getSkillSet().getCount());

    if (command == CommandType::Cancel) {
        phase = GamePhase::PlayerTurn;
    }
    else if (command == CommandType::Confirm) {
        chosenSkillIndex = menuSelection.getSelectedIndex();
        if (player.getSkillSet().get(chosenSkillIndex)->requiresTarget()) {
            phase = GamePhase::Targeting;
            targetCursor = player.getPosition();
        }
        else {
            useChosenSkill(player.getPosition());
        }
    }
}

void GameSession::executeTargeting(CommandType command) {
    Vectors direction = getDirection(command);
    Vectors movedCursor = targetCursor.add(direction);
    if (rules.getField().isOnBoard(movedCursor.get_x(), movedCursor.get_y())) {
        targetCursor = movedCursor;
    }

    if (command == CommandType::Cancel) {
        phase = GamePhase::ChoosingSkill;
        menuSelection.select(chosenSkillIndex);
    }
    else if (command == CommandType::Confirm) {
        useChosenSkill(targetCursor);
    }
}

void GameSession::executeRewardMenu(CommandType command) {
    Robot& player = rules.getPlayer();
    moveMenuSelection(command, (int)skillMenu.getRewardOptions(player).size());
    if (command == CommandType::Confirm) {
        logInfo(player.getName() + " chose the reward: "
            + skillMenu.getRewardOptions(player)[menuSelection.getSelectedIndex()]);
        player.consumeRankUp();
        skillMenu.applyReward(player, menuSelection.getSelectedIndex());
        phase = GamePhase::PlayerTurn;
        updatePhase();
    }
}

bool GameSession::movePlayer(Vectors direction) {
    Robot& player = rules.getPlayer();
    Field& field = rules.getField();
    Vectors destination = player.getPosition().add(direction);

    if (field.isOnBoard(destination.get_x(), destination.get_y()) == false) {
        addError("Out of bounds!");
        return false;
    }
    if (field.getCell(destination.get_x(), destination.get_y()).getIfCellPassable() == false) {
        addError("There is a wall!");
        return false;
    }

    std::vector<Robot*> allRobots = rules.getAllRobots();
    Robot* occupant = mover.findRobotAt(destination, allRobots);
    if (occupant != nullptr) {
        return interactWith(*occupant);
    }
    if (player.canMove() == false) {
        addError("You are slowed and cannot move - turn skipped.");
        return true;
    }
    mover.tryMove(player, destination, allRobots, field);
    logInfo(player.getName() + " moved to " + destination.toString());
    return true;
}

bool GameSession::interactWith(Robot& other) {
    Robot& player = rules.getPlayer();
    if (player.interact(other) == false) {
        addError("Not enough energy to attack - turn skipped.");
        return true;
    }
    messages.push_back(player.isOpponentOf(other) ? "You attacked the enemy!" : "You healed your ally!");
    logInfo(player.getName() + (player.isOpponentOf(other) ? " attacked " : " healed ") + other.getName());
    return true;
}

void GameSession::useChosenSkill(Vectors target) {
    Robot& player = rules.getPlayer();
    const InterfaceSkill* skill = player.getSkillSet().get(chosenSkillIndex);
    bool isOverloaded = player.canUseSkill() == false;

    rememberRobots();
    std::vector<Robot*> allRobots = rules.getAllRobots();
    bool isUsed = player.useSkill(chosenSkillIndex, SkillContext(rules.getField(), allRobots, target));
    if (isUsed) {
        logInfo(player.getName() + " used " + skill->getName() + " targeting " + target.toString());
    }
    else if (isOverloaded) {
        addError("Overload! The skill did not fire, the status is gone now.");
    }
    else if (player.getEnergy() < skill->getEnergyCost()) {
        addError("Not enough energy: " + skill->getName() + " needs " + std::to_string(skill->getEnergyCost()) + ".");
    }
    else {
        addError(skill->getName() + ": no valid target at " + target.toString() + " (out of range, wrong cell, or nobody there).");
    }
    reportChanges();

    phase = GamePhase::PlayerTurn;
    updatePhase();
}

void GameSession::endPlayerTurn() {
    rules.getPlayer().endTurn();

    rememberRobots();
    roundProcessor.runBotsTurn(rules, *logger);
    reportChanges();

    roundProcessor.finishRound(rules);
    beginPlayerTurn();
}

void GameSession::beginPlayerTurn() {
    rememberRobots();
    rules.getPlayer().startTurn();
    reportChanges();
}

void GameSession::updatePhase() {
    Robot& player = rules.getPlayer();
    if (player.isAlive() == false) {
        if (phase != GamePhase::GameOver) {
            logInfo(player.getName() + " is dead. Game over");
        }
        phase = GamePhase::GameOver;
    }
    else if (player.hasPendingRankUp()) {
        if (phase != GamePhase::ChoosingReward) {
            messages.push_back("Your rank increased! Choose a reward.");
            logInfo(player.getName() + " reached a new rank");
        }
        phase = GamePhase::ChoosingReward;
        menuSelection.reset();
    }
    else if (rules.areAllEnemiesDead()) {
        phase = GamePhase::LevelCompleted;
    }
    else {
        phase = GamePhase::PlayerTurn;
    }
}

void GameSession::startNextLevel(Level&& nextLevel) {
    int completedLevel = rules.getLevelNumber();
    rules.startNextLevel(std::move(nextLevel));
    phase = GamePhase::PlayerTurn;
    std::string text = "Level " + std::to_string(completedLevel) + " completed! Level "
        + std::to_string(rules.getLevelNumber()) + " started.";
    messages.push_back(text);
    logInfo(text);
}

void GameSession::markVictory() {
    logInfo("All levels are completed. Victory");
    phase = GamePhase::Victory;
}

void GameSession::replaceRules(GameRules&& loadedRules) {
    rules = std::move(loadedRules);
    phase = GamePhase::PlayerTurn;
    messages.clear();
}

const GameRules& GameSession::getRules() const {
    return rules;
}

GamePhase GameSession::getPhase() const {
    return phase;
}

std::vector<std::string> GameSession::getMenuOptions() const {
    switch (phase) {
    case GamePhase::ChoosingStartSkill:
        return skillMenu.getStartingSkillOptions();
    case GamePhase::ChoosingSkill:
        return skillMenu.getSkillOptions(rules.getPlayer());
    case GamePhase::ChoosingReward:
        return skillMenu.getRewardOptions(rules.getPlayer());
    default:
        return {};
    }
}

int GameSession::getMenuIndex() const {
    return menuSelection.getSelectedIndex();
}

Vectors GameSession::getTargetCursor() const {
    return targetCursor;
}

const std::vector<std::string>& GameSession::getMessages() const {
    return messages;
}