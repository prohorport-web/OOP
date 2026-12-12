#pragma once
#include <memory>
#include <string>
#include "game_interface.h"
#include "game_session.h"
#include "log_settings.h"
#include "logger.h"
#include "single_log_file.h"

template <typename LevelSource, typename LogFiles = SingleLogFile>
class Game : public InterfaceGame {
public:
    Game(LevelSource source, const LogSettings& logSettings)
        : logger(logSettings),
        levelSource(std::move(source)),
        session(createSession()) {}

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void startNewGame() override {
        session = createSession();
        logger.log(LogLevel::ProgramInfo, "New game started");
    }

    void execute(CommandType command) override {
        session.execute(command);
        if (session.getPhase() == GamePhase::LevelCompleted) {
            goToNextLevel();
        }
    }

    bool loadRules(std::unique_ptr<GameRules> loadedRules, std::string& errorMessage) override {
        if (loadedRules == nullptr || levelSource.hasLevel(loadedRules->getLevelNumber()) == false) {
            errorMessage = "the save does not match this game mode (level number)";
            return false;
        }
        session.replaceRules(std::move(*loadedRules));
        return true;
    }

    const GameSession& getSession() const override {
        return session;
    }

    bool isFinished() const override {
        return session.getPhase() == GamePhase::GameOver || session.getPhase() == GamePhase::Victory;
    }

    InterfaceLogger& getLogger() override {
        return logger;
    }

private:
    Logger<LogFiles> logger;
    LevelSource levelSource;
    GameSession session;

    GameSession createSession() {
        return GameSession(GameRules(levelSource.createLevel(1)), true, logger);
    }

    void goToNextLevel() {
        int nextLevelNumber = session.getRules().getLevelNumber() + 1;
        if (levelSource.hasLevel(nextLevelNumber)) {
            session.startNextLevel(levelSource.createLevel(nextLevelNumber));
        }
        else {
            session.markVictory();
        }
    }
};