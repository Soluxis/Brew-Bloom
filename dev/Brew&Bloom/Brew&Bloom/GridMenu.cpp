#include "GridMenu.h"


// ========================================
// CONSTRUCTOR
// ========================================

GridMenu::GridMenu(int columns)
    : mColumns(columns > 0 ? columns : 1),
    mSelectedIndex(-1)
{
}


// ========================================
// ADD OPTION
// ========================================

void GridMenu::AddOption(
    int id,
    bool enabled
)
{
    bool hadEnabledOption = HasEnabledOption();

    mOptions.push_back({ id, enabled });

    if (mSelectedIndex == -1 ||
        (enabled && !hadEnabledOption))
    {
        mSelectedIndex =
            static_cast<int>(mOptions.size()) - 1;
    }
}


// ========================================
// HANDLE INPUT
// ========================================

bool GridMenu::HandleInput(InputAction action)
{
    if (mSelectedIndex < 0)
    {
        return false;
    }

    int next = mSelectedIndex;

    int column = mSelectedIndex % mColumns;

    switch (action)
    {
    case InputAction::Up:
        next -= mColumns;
        break;

    case InputAction::Down:
        next += mColumns;
        break;

    case InputAction::Left:
        if (column > 0)
        {
            next--;
        }
        break;

    case InputAction::Right:
        if (column < mColumns - 1)
        {
            next++;
        }
        break;

    case InputAction::Confirm:
        return CanConfirm();

    default:
        return false;
    }

    if (next >= 0 &&
        next < static_cast<int>(mOptions.size()))
    {
        mSelectedIndex = next;
    }

    return false;
}


// ========================================
// CHECK FOR ENABLED OPTIONS
// ========================================

bool GridMenu::HasEnabledOption() const
{
    for (const GridOption& option : mOptions)
    {
        if (option.enabled)
        {
            return true;
        }
    }

    return false;
}


// ========================================
// CHECK OPTION AVAILABILITY
// ========================================

bool GridMenu::IsEnabled(int index) const
{
    return index >= 0 &&
        index < static_cast<int>(mOptions.size()) &&
        mOptions[index].enabled;
}


// ========================================
// CAN CONFIRM
// ========================================

bool GridMenu::CanConfirm() const
{
    return IsEnabled(mSelectedIndex);
}


// ========================================
// GET SELECTED ID
// ========================================

int GridMenu::GetSelectedId() const
{
    if (mSelectedIndex < 0)
    {
        return -1;
    }

    return mOptions[mSelectedIndex].id;
}


// ========================================
// GET SELECTED INDEX
// ========================================

int GridMenu::GetSelectedIndex() const
{
    return mSelectedIndex;
}


// ========================================
// GET COLUMN COUNT
// ========================================

int GridMenu::GetColumnCount() const
{
    return mColumns;
}