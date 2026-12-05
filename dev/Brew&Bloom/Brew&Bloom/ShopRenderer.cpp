#include "ShopRenderer.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <vector>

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
    std::cout << "  Seed planting is currently available.\n";
    std::cout << "  Plant growth, harvesting, brewing, and\n";
    std::cout << "  customer orders are under development.\n\n";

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
// CENTER TEXT
// ========================================

std::string ShopRenderer::CenterText(
    const std::string& text,
    int width
) const
{
    if (width <= 0)
    {
        return "";
    }

    int textLength = static_cast<int>(text.length());

    if (textLength >= width)
    {
        return text.substr(0, width);
    }

    int totalPadding = width - textLength;

    int leftPadding = totalPadding / 2;
    int rightPadding = totalPadding - leftPadding;

    return std::string(leftPadding, ' ') +
        text +
        std::string(rightPadding, ' ');
}


// ========================================
// CREATE PROGRESS BAR
// ========================================

std::string ShopRenderer::CreateProgressBar(
    int progress,
    int maximum,
    int width
) const
{
    if (maximum <= 0 || width <= 0)
    {
        return "";
    }

    if (progress < 0)
    {
        progress = 0;
    }

    if (progress > maximum)
    {
        progress = maximum;
    }

    int filled = static_cast<int>(
        static_cast<double>(progress) /
        maximum * width
        );

    int empty = width - filled;

    return "[" +
        std::string(filled, '#') +
        std::string(empty, '-') +
        "]";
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

void ShopRenderer::ShowGarden(
    const Garden& garden,
    const GameData& gameData
) const
{
    std::cout << "  ----------------------- GARDEN -----------------------------\n\n";

    const int cellWidth = 24;
    const int columns = 2;

    const std::vector<GardenPlot>& plots =
        garden.GetPlots();

    int plotCount = garden.GetPlotCount();

    std::string border =
        "+" + std::string(cellWidth, '-') +
        "+" + std::string(cellWidth, '-') + "+";

    for (int row = 0; row < plotCount; row += columns)
    {
        std::cout << "      " << border << "\n";

        // Each plot contains five lines
        for (int line = 0; line < 5; line++)
        {
            std::cout << "      |";

            for (int column = 0; column < columns; column++)
            {
                int index = row + column;

                std::string content;

                if (index < plotCount)
                {
                    const GardenPlot& plot = plots[index];

                    const Ingredient* ingredient =
                        gameData.GetIngredient(
                            plot.GetIngredientId()
                        );

                    switch (line)
                    {
                    case 0:
                        content = "PLOT " +
                            std::to_string(plot.GetPlotId());
                        break;

                    case 1:
                        content = plot.IsEmpty()
                            ? "."
                            : "\\|/";
                        break;

                    case 2:
                        content = ingredient != nullptr
                            ? ingredient->GetName()
                            : "EMPTY";
                        break;

                    case 3:
                        if (ingredient != nullptr)
                        {
                            content = CreateProgressBar(
                                plot.GetGrowthProgress(),
                                ingredient->GetGrowthTime(),
                                16
                            );
                        }
                        else
                        {
                            content = "Available";
                        }

                        break;

                    case 4:
                        if (ingredient != nullptr)
                        {
                            content =
                                std::to_string(
                                    plot.GetGrowthProgress()
                                ) +
                                " / " +
                                std::to_string(
                                    ingredient->GetGrowthTime()
                                ) +
                                " min";
                        }

                        break;
                    }
                }

                std::cout << CenterText(
                    content,
                    cellWidth
                );

                std::cout << "|";
            }

            std::cout << "\n";
        }
    }

    std::cout << "      " << border << "\n\n";

    std::cout << "  Available Plots: "
        << garden.GetAvailablePlotCount()
        << " / "
        << garden.GetPlotCount()
        << "\n\n";

    std::cout << "  Plant seeds to grow ingredients for your potions.\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// BREWING STATION
// ========================================

void ShopRenderer::ShowBrewing() const
{
    std::cout << "  ---------------------- BREWING -----------------------------\n\n";

    std::cout << "                     _____________\n";
    std::cout << "                    /             \\\n";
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
    bool atStorage,
    bool atGarden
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
    else if (atGarden)
    {
        std::cout << "\n  5. Plant Seed\n";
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
// PLOT SELECTION
// ========================================

void ShopRenderer::ShowPlotSelection(
    const Garden& garden,
    const GameData& gameData
) const
{
    std::cout << "  --------------------- SELECT PLOT --------------------------\n\n";

    for (const GardenPlot& plot : garden.GetPlots())
    {
        std::cout << "  "
            << plot.GetPlotId()
            << ". Plot "
            << plot.GetPlotId()
            << " - ";

        if (plot.IsEmpty())
        {
            std::cout << "Available";
        }
        else
        {
            const Ingredient* ingredient =
                gameData.GetIngredient(
                    plot.GetIngredientId()
                );

            if (ingredient != nullptr)
            {
                std::cout << ingredient->GetName()
                    << " (Occupied)";
            }
            else
            {
                std::cout << "Occupied";
            }
        }

        std::cout << "\n";
    }

    std::cout << "\n  0. Cancel\n\n";

    std::cout << "  ------------------------------------------------------------\n\n";
}


// ========================================
// SEED SELECTION
// ========================================

void ShopRenderer::ShowSeedSelection(
    const GameData& gameData,
    const Inventory& inventory,
    int plotId
) const
{
    std::cout << "  --------------------- SELECT SEED --------------------------\n\n";

    std::cout << "  Planting in Plot "
        << plotId
        << "\n\n";

    std::cout << "  "
        << std::left
        << std::setw(5) << "ID"
        << std::setw(18) << "Ingredient"
        << std::right
        << std::setw(8) << "Seeds"
        << std::setw(12) << "Growth"
        << std::setw(8) << "Yield"
        << "\n";

    std::cout << "  ------------------------------------------------------------\n";

    for (const Ingredient& ingredient : gameData.GetIngredients())
    {
        int seedQuantity = inventory.GetSeedQuantity(
            ingredient.GetId()
        );

        // Only display seeds the player owns
        if (seedQuantity <= 0)
        {
            continue;
        }

        std::string growthTime =
            std::to_string(ingredient.GetGrowthTime()) +
            " min";

        std::cout << "  "
            << std::left
            << std::setw(5) << ingredient.GetId()
            << std::setw(18) << ingredient.GetName()
            << std::right
            << std::setw(8) << seedQuantity
            << std::setw(12) << growthTime
            << std::setw(8) << ingredient.GetHarvestYield()
            << "\n";
    }

    std::cout << "  ------------------------------------------------------------\n\n";

    std::cout << "  0. Cancel\n\n";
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