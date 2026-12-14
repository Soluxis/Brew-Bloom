#pragma once

// ========================================
// INPUT ACTIONS
// ========================================

enum class InputAction
{
    None,
    Up,
    Down,
    Left,
    Right,
    Confirm,
    Cancel
};


// ========================================
// INPUT MANAGER
// ========================================

class InputManager
{
public:
    static InputAction GetInputAction();

    static int GetMenuChoice(int minimum, int maximum);

    static void WaitForEnter();
};