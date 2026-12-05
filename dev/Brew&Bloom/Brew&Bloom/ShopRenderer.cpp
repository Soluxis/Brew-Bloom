#include "ShopRenderer.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>

// ========================================
// CLEAR SCREEN
// ========================================

void ShopRenderer::ClearScreen() const
{
    std::system("cls");
}


// ========================================
// SHOW MESSAGE
// ========================================

void ShopRenderer::ShowMessage(
    const std::string& message
) const
{
    std::cout << "\n  " << message << "\n";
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
    std::cout << "  ========================================\n\n";

    std::cout << "      1. New Game\n";
    std::cout << "      2. Continue Game\n";
    std::cout << "      3. How to Play\n\n";
    std::cout << "      0. Exit\n\n";

    std::cout << "  ========================================\n\n";
}


// ========================================
// HOW TO PLAY
// ========================================

void ShopRenderer::ShowHowToPlay() const
{
    std::cout << "\n";
    std::cout << "  ========================================\n";
    std::cout << "               HOW TO PLAY\n";
    std::cout << "  ========================================\n\n";

    std::cout << "  Welcome to your very own potion shop!\n\n";

    std::cout << "  COUNTER\n";
    std::cout << "  Accept and fulfill customer orders.\n\n";

    std::cout << "  GARDEN\n";
    std::cout << "  Plant seeds, grow crops, and harvest\n";
    std::cout << "  ingredients for your potions.\n\n";

    std::cout << "  BREWING\n";
    std::cout << "  Combine ingredients to create potions.\n\n";

    std::cout << "  STORAGE\n";
    std::cout << "  View your seeds, ingredients, and\n";
    std::cout << "  ingredient information.\n\n";

    std::cout << "  Use numbered options to navigate.\n";
    std::cout << "  Switching stations does not advance time.\n\n";

    std::cout << "  DEVELOPMENT NOTE:\n";
    std::cout << "  Gardening, brewing, and customer orders\n";
    std::cout << "  are currently under development.\n\n";

    std::cout << "  ========================================\n";
}


// ========================================
// FORMAT TIME
// ========================================

std::string ShopRenderer::FormatTime(
    int totalMinutes
) const
{
    int hours = (totalMinutes / 60) % 24;
    int minutes = totalMinutes % 60;

    std::string period = hours >= 12 ? "PM" : "AM";

    int displayHours = hours % 12;

    if (displayHours == 0)
    {
        displayHours = 12;
    }

    std::ostringstream formattedTime;

    formattedTime << displayHours << ":"
        << std::setw(2)
        << std::setfill('0')
        << minutes
        << " "
        << period;

    return formattedTime.str();
}


// ========================================
// SHOP HEADER
// ========================================

void ShopRenderer::ShowShopHeader(
    int day,
    int currentTime,
    int shopLevel,
    int gold
) const
{
    std::cout << "\n";
    std::cout << "  ============================================================\n";
    std::cout << "                         BREW & BLOOM\n";
    std::cout << "  ============================================================\n";

    std::cout << "  Day: " << day
        << "    Time: " << FormatTime(currentTime)
        << "    Level: " << shopLevel
        << "    Gold: " << gold << " G\n";

    std::cout << "  ============================================================\n\n";
}


// ========================================
// COUNTER STATION
// ========================================

void ShopRenderer::ShowCounter() const
{
    std::cout << "  ---------------------- COUNTER -----------------------------\n\n";

    std::cout << "  Shop Status: Closed\n";
    std::cout << "  Morning Preparation\n\n";

    std::cout << "  Active Orders: 0\n\n";

    std::cout << "  No customers are currently waiting.\n\n";

    std::cout << "  Customer orders are coming soon!\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// GARDEN STATION
// ========================================

void ShopRenderer::ShowGarden() const
{
    std::cout << "  ----------------------- GARDEN -----------------------------\n\n";

    std::cout << "      +------------------+------------------+\n";
    std::cout << "      |      PLOT 1      |      PLOT 2      |\n";
    std::cout << "      |                  |                  |\n";
    std::cout << "      |      EMPTY       |      EMPTY       |\n";
    std::cout << "      |                  |                  |\n";
    std::cout << "      +------------------+------------------+\n";
    std::cout << "      |      PLOT 3      |      PLOT 4      |\n";
    std::cout << "      |                  |                  |\n";
    std::cout << "      |      EMPTY       |      EMPTY       |\n";
    std::cout << "      |                  |                  |\n";
    std::cout << "      +------------------+------------------+\n\n";

    std::cout << "  Available Plots: 4 / 4\n\n";

    std::cout << "  Planting and harvesting are coming soon!\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// BREWING STATION
// ========================================

void ShopRenderer::ShowBrewing() const
{
    std::cout << "  ---------------------- BREWING -----------------------------\n\n";

    std::cout << "                    _______________\n";
    std::cout << "                   (_______________)\n";
    std::cout << "                   /               \\\n";
    std::cout << "                  |                 |\n";
    std::cout << "                  |                 |\n";
    std::cout << "                   \\_______________/\n";
    std::cout << "                     /           \\\n\n";

    std::cout << "  Cauldron Status: Idle\n";
    std::cout << "  Current Potion: None\n";
    std::cout << "  Brewing Progress: 0%\n\n";

    std::cout << "  Potion brewing is coming soon!\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// STORAGE STATION
// ========================================

void ShopRenderer::ShowStorage(
    const GameData& gameData,
    const Inventory& inventory
) const
{
    std::cout << "  ---------------------- STORAGE -----------------------------\n\n";

    std::cout << "  "
        << std::left
        << std::setw(5) << "ID"
        << std::setw(18) << "Ingredient"
        << std::setw(12) << "Rarity"
        << std::right
        << std::setw(8) << "Seeds"
        << std::setw(12) << "Harvested"
        << "\n";

    std::cout << "  ------------------------------------------------------------\n";

    for (const InventoryItem& item : inventory.GetItems())
    {
        const Ingredient* ingredient =
            gameData.GetIngredient(item.ingredientId);

        if (ingredient == nullptr)
        {
            continue;
        }

        std::cout << "  "
            << std::left
            << std::setw(5) << ingredient->GetId()
            << std::setw(18) << ingredient->GetName()
            << std::setw(12) << ingredient->GetRarityName()
            << std::right
            << std::setw(8) << item.seedQuantity
            << std::setw(12) << item.ingredientQuantity
            << "\n";
    }

    std::cout << "  ------------------------------------------------------------\n\n";

    std::cout << "  Total Seeds: "
        << inventory.GetTotalSeeds()
        << "\n";

    std::cout << "  Total Ingredients: "
        << inventory.GetTotalIngredients()
        << "\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// STATION NAVIGATION
// ========================================

void ShopRenderer::ShowStationNavigation(
    bool atStorage
) const
{
    std::cout << "\n  STATION NAVIGATION\n\n";

    std::cout << "  1. Counter\n";
    std::cout << "  2. Garden\n";
    std::cout << "  3. Brewing\n";
    std::cout << "  4. Storage\n";

    if (atStorage)
    {
        std::cout << "\n  5. Inspect Ingredient\n";
    }

    std::cout << "\n  0. Return to Main Menu\n\n";

    std::cout << "  ============================================================\n\n";
}


// ========================================
// INGREDIENT SELECTION
// ========================================

void ShopRenderer::ShowIngredientSelection(
    const GameData& gameData
) const
{
    std::cout << "  ---------------- INSPECT INGREDIENT ------------------------\n\n";

    for (const Ingredient& ingredient : gameData.GetIngredients())
    {
        std::cout << "  "
            << ingredient.GetId()
            << ". "
            << ingredient.GetName()
            << " ("
            << ingredient.GetRarityName()
            << ")\n";
    }

    std::cout << "\n  0. Return to Storage\n\n";

    std::cout << "  ------------------------------------------------------------\n\n";
}


// ========================================
// INGREDIENT DETAILS
// ========================================

void ShopRenderer::ShowIngredientDetails(
    const Ingredient& ingredient,
    const Inventory& inventory
) const
{
    std::cout << "  ---------------- INGREDIENT DETAILS ------------------------\n\n";

    std::cout << "  " << ingredient.GetName() << "\n\n";

    std::cout << "  Rarity: "
        << ingredient.GetRarityName()
        << "\n\n";

    std::cout << "  " << ingredient.GetDescription() << "\n\n";

    std::cout << "  Growth Time: "
        << ingredient.GetGrowthTime()
        << " minutes\n";

    std::cout << "  Harvest Yield: "
        << ingredient.GetHarvestYield()
        << "\n";

    std::cout << "  Seed Cost: "
        << ingredient.GetSeedCost()
        << " G\n\n";

    std::cout << "  ------------------- YOUR INVENTORY -------------------------\n\n";

    std::cout << "  Seeds Owned: "
        << inventory.GetSeedQuantity(ingredient.GetId())
        << "\n";

    std::cout << "  Ingredients Owned: "
        << inventory.GetIngredientQuantity(ingredient.GetId())
        << "\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// EXIT CONFIRMATION
// ========================================

void ShopRenderer::ShowExitConfirmation() const
{
    std::cout << "\n  Return to the main menu?\n";
    std::cout << "  Unsaved progress will be lost.\n\n";

    std::cout << "  1. Yes, return to main menu\n";
    std::cout << "  0. No, continue playing\n\n";
}