#include "ShopRenderer.h"

#include <iostream>
#include <cstdlib>

// ========================================
// CLEAR SCREEN
// ========================================

void ShopRenderer::ClearScreen() const
{
    std::system("cls");
}


// ========================================
// MAIN MENU
// ========================================

void ShopRenderer::ShowMainMenu() const
{
    std::cout << "\n";
    std::cout << "  ========================================\n";
    std::cout << "              BREW & BLOOM\n";
    std::cout << "           Grow. Brew. Prosper.\n";
    std::cout << "  ========================================\n";
    std::cout << "\n";
    std::cout << "      1. New Game\n";
    std::cout << "      2. Continue Game\n";
    std::cout << "      3. How to Play\n";
    std::cout << "\n";
    std::cout << "      0. Exit\n";
    std::cout << "\n";
    std::cout << "  ========================================\n";
    std::cout << "\n";
}


// ========================================
// MESSAGE DISPLAY
// ========================================

void ShopRenderer::ShowMessage(const std::string& message) const
{
    std::cout << "\n  " << message << "\n";
}