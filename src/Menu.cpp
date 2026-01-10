#include "Menu.h"
#include "resource.h"

Menu::Menu() : currentMenu(MENU_MAIN), selectedOption(0), maxLevels(MAX_LEVELS) {
}

void Menu::Initialize() {
    mainMenuOptions = {
        "Start Game",
        "Level Select",
        "High Scores",
        "Options",
        "Debug Power-ups",
        "Exit"
    };
    
    // Generate level select options
    for (int i = 1; i <= maxLevels; i++) {
        levelSelectOptions.push_back("Level " + std::to_string(i));
    }
    levelSelectOptions.push_back("Back");
    
    // Options menu will be updated dynamically
    optionsMenuOptions = {
        "800x600",
        "1280x800",
        "1600x900",
        "1920x1080",
        "Back"
    };
    
    // Debug menu for testing power-ups
    debugMenuOptions = {
        "Kill Paddle",
        "Extra Life",
        "Level Warp",
        "Double Points",
        "Brick Thru",
        "Fireball",
        "Fast Ball",
        "Slow Ball",
        "Shrink Ball",
        "Mega Ball",
        "Split Ball",
        "Eight Balls",
        "Gravity Ball",
        "Grab Paddle",
        "Laser Paddle",
        "Expand Paddle",
        "Shrink Paddle",
        "Super Shrink",
        "Falling Bricks",
        "Zap Bricks",
        "Expand Exploding",
        "Explode",
        "Lightning",
        "Back"
    };
    
    currentMenu = MENU_MAIN;
    selectedOption = 0;
}

void Menu::NavigateUp() {
    selectedOption--;
    const auto& options = GetCurrentOptions();
    if (selectedOption < 0) {
        selectedOption = (int)options.size() - 1;
    }
}

void Menu::NavigateDown() {
    selectedOption++;
    const auto& options = GetCurrentOptions();
    if (selectedOption >= (int)options.size()) {
        selectedOption = 0;
    }
}

void Menu::NavigateLeft() {
    if (currentMenu == MENU_LEVEL_SELECT) {
        // In level select, navigate through levels (0 to maxLevels-1 are levels, maxLevels is "Back")
        if (selectedOption > 0) {
            selectedOption--;
        } else if (selectedOption == 0) {
            selectedOption = maxLevels; // Go to "Back" option
        }
    } else {
        NavigateUp();
    }
}

void Menu::NavigateRight() {
    if (currentMenu == MENU_LEVEL_SELECT) {
        // In level select, navigate through levels
        if (selectedOption < maxLevels) {
            selectedOption++;
        } else {
            selectedOption = 0; // Wrap to Level 1
        }
    } else {
        NavigateDown();
    }
}

void Menu::Select() {
    // Selection handling is done in Game class
}

void Menu::Back() {
    if (currentMenu != MENU_MAIN) {
        currentMenu = MENU_MAIN;
        selectedOption = 0;
    }
}

const std::vector<std::string>& Menu::GetCurrentOptions() const {
    switch (currentMenu) {
        case MENU_MAIN:
            return mainMenuOptions;
        case MENU_LEVEL_SELECT:
            return levelSelectOptions;
        case MENU_OPTIONS:
            return optionsMenuOptions;
        case MENU_DEBUG:
            return debugMenuOptions;
        default:
            return mainMenuOptions;
    }
}

void Menu::SetMenu(MenuState menu) {
    currentMenu = menu;
    selectedOption = 0;
}

void Menu::Reset() {
    currentMenu = MENU_MAIN;
    selectedOption = 0;
}
