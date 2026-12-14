#pragma once

#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"
#include "Menu.h"
#include "GridMenu.h"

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

    void ShowMessage(
        const std::string& message
    ) const;

    // Interactive menus
    void ShowMenu(const Menu& menu) const;

    void ShowMainMenu() const;

    void ShowHowToPlay() const;

    // Shop interface
    void ShowShopHeader(
        int day,
        int currentTime,
        int shopLevel,
        int gold
    ) const;

    void ShowStationNavigation() const;

    void ShowExitConfirmation() const;

    // Stations
    void ShowCounter(
        int currentTime,
        int openingTime,
        int closingTime,
        int endTime
    ) const;

    void ShowGarden(
        const Garden& garden,
        const GameData& gameData,
        const GridMenu* selection = nullptr
    ) const;

    void ShowBrewing() const;

    void ShowStorage(
        const GameData& gameData,
        const Inventory& inventory
    ) const;

    // Ingredient selection
    void ShowIngredientSelection(
        const GameData& gameData
    ) const;

    void ShowIngredientDetails(
        const Ingredient& ingredient,
        const Inventory& inventory
    ) const;

    // Gardening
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