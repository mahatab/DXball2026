#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

enum MenuState {
    MENU_MAIN,
    MENU_LEVEL_SELECT,
    MENU_HIGH_SCORES,
    MENU_OPTIONS,
    MENU_DEBUG,
    MENU_NONE
};

class Menu {
private:
    MenuState currentMenu;
    int selectedOption;
    std::vector<std::string> mainMenuOptions;
    std::vector<std::string> levelSelectOptions;
    std::vector<std::string> optionsMenuOptions;
    std::vector<std::string> debugMenuOptions;
    int maxLevels;
    
public:
    Menu();
    
    void Initialize();
    void NavigateUp();
    void NavigateDown();
    void NavigateLeft();
    void NavigateRight();
    void Select();
    void Back();
    
    MenuState GetCurrentMenu() const { return currentMenu; }
    int GetSelectedOption() const { return selectedOption; }
    const std::vector<std::string>& GetCurrentOptions() const;
    int GetMaxLevels() const { return maxLevels; }
    
    void SetMenu(MenuState menu);
    void Reset();
};

#endif // MENU_H
