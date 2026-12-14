#include "Menu.h"


// ========================================
// CONSTRUCTOR
// ========================================

Menu::Menu()
    : mSelectedIndex(-1)
{
}


// ========================================
// ADD OPTION
// ========================================

void Menu::AddOption(
    int id,
    const std::string& label,
    bool enabled
)
{
    MenuOption option;

    option.id = id;
    option.label = label;
    option.enabled = enabled;

    mOptions.push_back(option);

    // Select the first available option
    if (mSelectedIndex == -1 && enabled)
    {
        mSelectedIndex =
            static_cast<int>(mOptions.size()) - 1;
    }
}


// ========================================
// CLEAR MENU
// ========================================

void Menu::Clear()
{
    mOptions.clear();

    mSelectedIndex = -1;
}


// ========================================
// MOVE UP
// ========================================

void Menu::MoveUp()
{
    if (!HasSelection())
    {
        return;
    }

    int optionCount =
        static_cast<int>(mOptions.size());

    int nextIndex = mSelectedIndex;

    for (int i = 0; i < optionCount; i++)
    {
        nextIndex--;

        // Wrap to the bottom
        if (nextIndex < 0)
        {
            nextIndex = optionCount - 1;
        }

        // Skip disabled options
        if (mOptions[nextIndex].enabled)
        {
            mSelectedIndex = nextIndex;

            return;
        }
    }
}


// ========================================
// MOVE DOWN
// ========================================

void Menu::MoveDown()
{
    if (!HasSelection())
    {
        return;
    }

    int optionCount =
        static_cast<int>(mOptions.size());

    int nextIndex = mSelectedIndex;

    for (int i = 0; i < optionCount; i++)
    {
        nextIndex++;

        // Wrap to the top
        if (nextIndex >= optionCount)
        {
            nextIndex = 0;
        }

        // Skip disabled options
        if (mOptions[nextIndex].enabled)
        {
            mSelectedIndex = nextIndex;

            return;
        }
    }
}


// ========================================
// HANDLE INPUT
// ========================================

bool Menu::HandleInput(InputAction action)
{
    switch (action)
    {
    case InputAction::Up:
        MoveUp();
        break;

    case InputAction::Down:
        MoveDown();
        break;

    case InputAction::Confirm:
        return HasSelection();

    default:
        break;
    }

    return false;
}


// ========================================
// GET SELECTED ID
// ========================================

int Menu::GetSelectedId() const
{
    if (!HasSelection())
    {
        return -1;
    }

    return mOptions[mSelectedIndex].id;
}


// ========================================
// GET SELECTED INDEX
// ========================================

int Menu::GetSelectedIndex() const
{
    return mSelectedIndex;
}


// ========================================
// HAS SELECTION
// ========================================

bool Menu::HasSelection() const
{
    return mSelectedIndex >= 0 &&
        mSelectedIndex <
        static_cast<int>(mOptions.size()) &&
        mOptions[mSelectedIndex].enabled;
}


// ========================================
// GET OPTIONS
// ========================================

const std::vector<MenuOption>& Menu::GetOptions() const
{
    return mOptions;
}