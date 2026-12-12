#include <ctime>
#include <cstdlib>
#include <iostream>
#include "application.h"
#include "default_style_provider.h"
#include "file_style_provider.h"
#include "fixed_level_source.h"
#include "game.h"
#include "infinite_level_source.h"
#include "random_level_source.h"
#include "separate_log_files.h"
#include "single_log_file.h"

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    try {
        LogSettings logSettings;
        std::string logSettingsError;
        bool isLogSettingsRead = logSettings.loadFromFile("logging.txt", logSettingsError);

        Game<RandomLevelSource<2>, SingleLogFile> game((RandomLevelSource<2>()), logSettings);
        if (isLogSettingsRead == false) {
            game.getLogger().log(LogLevel::ProgramError, "Log settings file is not used (" + logSettingsError + ")");
        }

        Application<FileStyleProvider> application(game, FileStyleProvider("render_style.txt"), "controls.txt", "save.txt");
        application.run();
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
    }
    return 0;
}