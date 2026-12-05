#pragma once

#include "GameData.h"
#include "Inventory.h"

#include <string>

class ShopRenderer
{
private:
    std::string FormatTime(int totalMinutes) const;

public:
    // General rendering
    void ClearScreen() const;
    void ShowMessage(const std::string& message) const;

    // Main menu
    void ShowMainMenu() const;
    void ShowHowToPlay() const;

    // Shop interface
    void ShowShopHeader(
        int day,
        int currentTime,
        int shopLevel,
        int gold
    ) const;

    void ShowStationNavigation(bool atStorage) const;
    void ShowExitConfirmation() const;

    // Station screens
    void ShowCounter() const;
    void ShowGarden() const;
    void ShowBrewing() const;

    void ShowStorage(
        const GameData& gameData,
        const Inventory& inventory
    ) const;

    // Ingredient information
    void ShowIngredientSelection(
        const GameData& gameData
    ) const;

    void ShowIngredientDetails(
        const Ingredient& ingredient,
        const Inventory& inventory
    ) const;
};