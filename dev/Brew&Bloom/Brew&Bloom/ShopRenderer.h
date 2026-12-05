#pragma once

#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"

#include <string>

class ShopRenderer
{
private:
    std::string FormatTime(int totalMinutes) const;

    std::string CenterText(
        const std::string& text,
        int width
    ) const;

    std::string CreateProgressBar(
        int progress,
        int maximum,
        int width
    ) const;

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

    void ShowStationNavigation(
        bool atStorage,
        bool atGarden
    ) const;

    void ShowExitConfirmation() const;

    // Station screens
    void ShowCounter(
        int currentTime,
        int openingTime,
        int closingTime,
        int endTime
    ) const;

    void ShowGarden(
        const Garden& garden,
        const GameData& gameData
    ) const;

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

    // Garden interactions
    void ShowPlotSelection(
        const Garden& garden,
        const GameData& gameData
    ) const;

    void ShowSeedSelection(
        const GameData& gameData,
        const Inventory& inventory,
        int plotId
    ) const;

    void ShowHarvestSelection(
        const Garden& garden,
        const GameData& gameData
    ) const;
};