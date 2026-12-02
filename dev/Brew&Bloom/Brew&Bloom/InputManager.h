#pragma once

class InputManager
{
public:
    static int GetMenuChoice(int minimum, int maximum);
    static void WaitForEnter();
};