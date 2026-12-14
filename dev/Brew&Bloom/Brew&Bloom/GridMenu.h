#pragma once

#include "InputManager.h"

#include <vector>


// ========================================
// GRID OPTION
// ========================================

struct GridOption
{
    int id;
    bool enabled;
};


// ========================================
// GRID MENU
// ========================================

class GridMenu
{
private:
    std::vector<GridOption> mOptions;

    int mColumns;
    int mSelectedIndex;

public:
    explicit GridMenu(int columns);

    void AddOption(
        int id,
        bool enabled = true
    );

    bool HandleInput(InputAction action);

    bool HasEnabledOption() const;
    bool CanConfirm() const;

    int GetSelectedId() const;
    int GetSelectedIndex() const;
    int GetColumnCount() const;

    bool IsEnabled(int index) const;
};