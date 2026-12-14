#pragma once

#include "InputManager.h"

#include <string>
#include <vector>


// ========================================
// MENU OPTION
// ========================================

struct MenuOption
{
    int id;
    std::string label;
    bool enabled;
};


// ========================================
// MENU
// ========================================

class Menu
{
private:
    std::vector<MenuOption> mOptions;

    int mSelectedIndex;

public:
    Menu();

    // Menu management
    void AddOption(
        int id,
        const std::string& label,
        bool enabled = true
    );

    void Clear();

    // Navigation
    void MoveUp();
    void MoveDown();

    bool HandleInput(InputAction action);

    // Selection information
    int GetSelectedId() const;
    int GetSelectedIndex() const;

    bool HasSelection() const;

    const std::vector<MenuOption>& GetOptions() const;
};