#include "ShopRenderer.h"
#include "ConsoleStyle.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <limits>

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
    std::cout << "\n  ";
    if (message.find("[!]") == 0)
        std::cout << ConsoleStyle::Gold() << message << ConsoleStyle::Reset();
    else
        std::cout << message;
    std::cout << "\n";
}


// ========================================
// MAIN MENU
// ========================================

void ShopRenderer::ShowMainMenu() const
{
    std::cout << "\n";
    std::cout << "  ========================================\n";
    std::cout << ConsoleStyle::Green() << "              BREW & BLOOM" << ConsoleStyle::Reset() << "\n";
    std::cout << "           Grow. Brew. Prosper.\n";
    std::cout << "  ========================================\n";
}


// ========================================
// SHOW INTERACTIVE MENU
// ========================================

void ShopRenderer::ShowMenu(const Menu& menu) const
{
    const std::vector<MenuOption>& options = menu.GetOptions();
    int selectedIndex = menu.GetSelectedIndex();

    std::cout << "\n";

    for (int i = 0; i < static_cast<int>(options.size()); i++)
    {
        const MenuOption& option = options[i];
        const char* color = !option.enabled ? ConsoleStyle::Dim() :
            i == selectedIndex ? ConsoleStyle::Cyan() : "";
        std::cout << color << (i == selectedIndex ? "  > " : "    ")
            << option.label;
        if (!option.enabled)
        {
            std::cout << " [--]";
        }
        std::cout << ConsoleStyle::Reset() << "\n";
    }
    std::cout << std::flush;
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
    std::cout << "  Customers arrive during business hours.\n";
    std::cout << "  Visit the counter to view their requests.\n";
    std::cout << "  Serve a matching finished potion to receive gold.\n";
    std::cout << "  Serving takes 5 in-game minutes.\n";
    std::cout << "  Fast service earns tips and reputation.\n";
    std::cout << "  Potion quality also affects reputation.\n";
    std::cout << "  Growing reputation unlocks higher shop levels.\n";
    std::cout << "  Customers leave when their patience runs out.\n";
    std::cout << "  An exclamation mark means 10 minutes or less remain.\n\n";

    std::cout << "  GARDEN\n";
    std::cout << "  Plant seeds in available garden plots.\n";
    std::cout << "  Crops grow whenever time advances.\n";
    std::cout << "  Harvest mature crops to receive ingredients.\n";
    std::cout << "  Harvested plots become available again.\n\n";

    std::cout << "  SEED SUPPLIER\n";
    std::cout << "  Buy seeds with gold from any station.\n";
    std::cout << "  Common seeds unlock at level 1, uncommon at 2, rare at 3.\n";
    std::cout << "  Purchase up to 10 seeds at once in 5 game minutes.\n\n";

    std::cout << "  SHOP UPGRADES\n";
    std::cout << "  Buy permanent automation for ingredients and potion QTEs.\n";
    std::cout << "  Owned upgrades toggle between automatic and manual for free.\n";
    std::cout << "  Automation scores 90%; recipes and timing still matter.\n\n";

    std::cout << "  BREWING\n";
    std::cout << "  Select a recipe and add harvested ingredients.\n";
    std::cout << "  Brewing starts automatically when the required count is added.\n\n";

    std::cout << "  STORAGE\n";
    std::cout << "  View your seeds, harvested ingredients,\n";
    std::cout << "  and ingredient information.\n\n";

    std::cout << "  TIME MANAGEMENT\n";
    std::cout << "  Planting a seed takes 5 minutes.\n";
    std::cout << "  Harvesting a crop takes 5 minutes.\n";
    std::cout << "  Waiting advances time by 10 minutes.\n";
    std::cout << "  All planted crops grow simultaneously.\n";
    std::cout << "  Switching stations does not advance time.\n\n";

    std::cout << "  SHOP HOURS\n";
    std::cout << "  Morning Preparation: 7 AM - 8 AM\n";
    std::cout << "  Business Hours:      8 AM - 4 PM\n";
    std::cout << "  Closing Preparation: 4 PM - 5 PM\n\n";

    std::cout << "  SAVE AND LOAD\n";
    std::cout << "  Save Game stores your current progress in one local save slot.\n";
    std::cout << "  Continue Game resumes that saved shop from the main menu.\n\n";

    std::cout << "  Menus: Up/Down or W/S to navigate.\n";
    std::cout << "  Enter selects, Escape goes back or exits.\n";
    std::cout << "  Use arrow keys or WASD to select garden plots.\n\n";

    std::cout << "  END OF DAY\n";
    std::cout << "  At 5 PM, review your sales, expenses and reputation.\n";
    std::cout << "  Start the next day at 7 AM with your current supplies.\n";
    std::cout << "  Crops grow overnight; unfinished brews are paused.\n\n";
    std::cout << "  DEMAND FORECAST\n";
    std::cout << "  Check today's and tomorrow's featured potions from any station.\n";
    std::cout << "  Featured recipes are more likely within their rarity tier.\n";
    std::cout << "  Other recipes can still be requested. Plan stock accordingly.\n\n";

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
    const ReputationManager& reputation,
    int gold
) const
{
    std::cout << "\n";
    std::cout << "  ============================================================\n";
    std::cout << ConsoleStyle::Green() << "                         BREW & BLOOM" << ConsoleStyle::Reset() << "\n";
    std::cout << "  ============================================================\n";

    std::cout << "  Day: " << day
        << "    Time: " << FormatTime(currentTime)
        << "    Level: " << reputation.GetShopLevel()
        << "    " << ConsoleStyle::Gold() << "Gold: " << gold << " G"
        << ConsoleStyle::Reset() << "\n";

    int nextThreshold = reputation.GetNextLevelThreshold();

    std::cout << "  Reputation: " << ConsoleStyle::Purple() << reputation.GetReputation()
        << ConsoleStyle::Reset();

    if (nextThreshold >= 0)
    {
        int levelStart = ReputationManager::GetLevelThreshold(reputation.GetShopLevel());
        std::cout << "/" << nextThreshold << " "
            << ConsoleStyle::Purple()
            << CreateProgressBar(reputation.GetReputation() - levelStart,
                nextThreshold - levelStart, 10) << ConsoleStyle::Reset();
    }
    else
    {
        std::cout << " [MAX LEVEL]";
    }

    std::cout << "  " << ReputationManager::GetLevelName(reputation.GetShopLevel())
        << "\n";

    std::cout << "  ============================================================\n\n";
}


// ========================================
// CUSTOMER NOTIFICATIONS
// ========================================
void ShopRenderer::ShowOrderNotifications(
    const OrderManager& orders, const OrderUpdateResult& recentUpdate,
    int currentTime, bool showWaitingCount, int departureReputation) const
{
    if (recentUpdate.arrivals > 0 ||
        !recentUpdate.expiredCustomerIds.empty() ||
        !recentUpdate.endOfDayCustomerIds.empty())
    {
        std::cout << "  Customers: ";
        bool hasEvent = false;
        if (recentUpdate.arrivals > 0)
        {
            std::cout << "+" << recentUpdate.arrivals << " arrived";
            hasEvent = true;
        }

        if (!recentUpdate.expiredCustomerIds.empty())
        {
            if (hasEvent) { std::cout << " | "; }
            std::cout << recentUpdate.expiredCustomerIds.size() << " left (impatient)";
            hasEvent = true;
        }

        if (!recentUpdate.endOfDayCustomerIds.empty())
        {
            if (hasEvent) { std::cout << " | "; }
            std::cout << recentUpdate.endOfDayCustomerIds.size() << " left (day ended)";
        }

        if (!recentUpdate.expiredCustomerIds.empty() ||
            !recentUpdate.endOfDayCustomerIds.empty())
        {
            std::cout << " | REP " << departureReputation;
        }

        std::cout << "\n";
    }

    int activeOrders = orders.GetActiveOrderCount();
    int urgentOrders = orders.GetUrgentOrderCount(currentTime);

    if ((showWaitingCount && activeOrders > 0) || urgentOrders > 0)
    {
        std::cout << "  " << ConsoleStyle::Gold() << "[!] ";
        if (showWaitingCount && activeOrders > 0)
        {
            std::cout << activeOrders << " order(s) waiting";
            if (urgentOrders > 0) { std::cout << " | "; }
        }

        if (urgentOrders > 0)
        {
            std::cout << ConsoleStyle::Red() << urgentOrders << " urgent (10 min or less)";
        }

        std::cout << ConsoleStyle::Reset() << "\n";
    }
}

// ========================================
// COUNTER STATION
// ========================================

void ShopRenderer::ShowCounter(
    int currentTime,
    int openingTime,
    int closingTime,
    int endTime,
    int shopLevel,
    const OrderManager& orders,
    const GameData& gameData,
    const Inventory& inventory
) const
{
    std::cout << ConsoleStyle::Cyan() << "  ---------------------- COUNTER -----------------------------" << ConsoleStyle::Reset() << "\n\n";

    if (currentTime < openingTime)
    {
        std::cout << "  Shop Status: " << ConsoleStyle::Dim() << "Closed" << ConsoleStyle::Reset() << "\n";
        std::cout << "  Morning Preparation\n\n";

        std::cout << "  Opens in: "
            << openingTime - currentTime
            << " minutes\n\n";
    }
    else if (currentTime < closingTime)
    {
        std::cout << "  Shop Status: " << ConsoleStyle::Green() << "Open" << ConsoleStyle::Reset() << "\n";
        std::cout << "  Business Hours\n\n";

        std::cout << "  Closes in: "
            << closingTime - currentTime
            << " minutes\n\n";
    }
    else if (currentTime < endTime)
    {
        std::cout << "  Shop Status: " << ConsoleStyle::Dim() << "Closed" << ConsoleStyle::Reset() << "\n";
        std::cout << "  Closing Preparation - No new customers\n\n";

        std::cout << "  Day ends in: "
            << endTime - currentTime
            << " minutes\n\n";
    }
    else
    {
        std::cout << "  Shop Status: " << ConsoleStyle::Dim() << "Closed" << ConsoleStyle::Reset() << "\n";
        std::cout << "  End of Day\n\n";
    }

    const DemandForecast& forecast = orders.GetTodayForecast();
    std::cout << "  " << ConsoleStyle::Cyan() << "[?] TODAY'S DEMAND - DAY "
        << forecast.GetDay() << ConsoleStyle::Reset() << "\n";
    bool featured = false;
    for (int id : forecast.GetFeaturedPotionIds())
    {
        const Potion* potion = gameData.GetPotion(id);
        if (!potion || OrderManager::GetRarityWeight(potion->GetRarity(), shopLevel) == 0)
            continue;
        featured = true;
        std::cout << "    " << ConsoleStyle::Green() << potion->GetName()
            << ConsoleStyle::Reset() << " | " << forecast.GetRarityShare(*potion, gameData.GetPotions())
            << "% of " << potion->GetRarityName() << " | Stock: "
            << inventory.GetPotionQuantity(id) << "\n";
    }
    if (!featured) { std::cout << "    No featured recipe at this level.\n"; }
    std::cout << "    View Forecast for recipes and tomorrow's demand.\n";
    std::cout << "  ------------------------------------------------------------\n";

    int activeOrders = orders.GetActiveOrderCount();
    int capacity = OrderManager::GetCapacity(shopLevel);

    std::cout << "  Active Orders: " << activeOrders << " / " << capacity;

    if (activeOrders >= capacity)
    {
        std::cout << "  [COUNTER FULL]";
    }

    std::cout << "\n\n";

    if (activeOrders == 0)
    {
        std::cout << "  No customers are currently waiting.\n\n";
    }
    else
    {
        std::ios::fmtflags previousFlags = std::cout.flags();

        std::cout << std::left
            << "  " << std::setw(4) << "ID"
            << std::setw(9) << "Customer"
            << std::setw(24) << "Requested Potion"
            << std::setw(6) << "Stock"
            << "Patience Left\n";

        std::cout << "  " << std::string(59, '-') << "\n";

        for (const Customer& customer : orders.GetCustomers())
        {
            if (!customer.IsWaiting())
            {
                continue;
            }

            const Potion* potion = gameData.GetPotion(customer.GetPotionId());
            std::string potionName = potion ? potion->GetName() : "Unknown";

            int remaining = customer.GetRemainingPatience(currentTime);

            std::cout << "  " << std::setw(4) << customer.GetId()
                << std::setw(9) << customer.GetName()
                << std::setw(24) << potionName.substr(0, 23)
                << (inventory.GetPotionQuantity(customer.GetPotionId()) > 0 ? ConsoleStyle::Green() : ConsoleStyle::Gold())
                << std::setw(6) << inventory.GetPotionQuantity(customer.GetPotionId()) << ConsoleStyle::Reset()
                << (remaining <= OrderManager::URGENT_PATIENCE_MINUTES ? ConsoleStyle::Red() :
                    remaining <= customer.GetPatience() / 2 ? ConsoleStyle::Gold() : ConsoleStyle::Green())
                << CreateProgressBar(remaining, customer.GetPatience(), 8)
                << " " << std::setw(4) << (std::to_string(remaining) + "m") << ConsoleStyle::Reset();

            if (remaining <= OrderManager::URGENT_PATIENCE_MINUTES)
            {
                std::cout << ConsoleStyle::Red() << " !" << ConsoleStyle::Reset();
            }

            std::cout << "\n";
        }

        std::cout.flags(previousFlags);
        std::cout << "\n  ! = 10 minutes or less remaining.\n";
        std::cout << "  Stock = matching finished bottles in storage.\n\n";
    }

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// CUSTOMER ORDER DETAILS
// ========================================
void ShopRenderer::ShowOrderDetails(const Customer& customer,
    const GameData& gameData, const Inventory& inventory, int currentTime) const
{
    const Potion* potion = gameData.GetPotion(customer.GetPotionId());
    if (potion == nullptr) { return; }

    int remaining = customer.GetRemainingPatience(currentTime);

    std::cout << ConsoleStyle::Cyan() << "  ---------------------- ORDER DETAILS -----------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Customer #" << customer.GetId() << ": "
        << customer.GetName() << "\n";
    std::cout << "  Request: " << potion->GetName() << "\n";
    std::cout << "  Rarity: " << potion->GetRarityName() << "\n";
    std::cout << "  Patience: " << CreateProgressBar(remaining, customer.GetPatience(), 12)
        << " " << remaining << " / " << customer.GetPatience() << " min\n";
    std::cout << "  Bottles in stock: "
        << inventory.GetPotionQuantity(potion->GetId()) << "\n";
    std::cout << "  Base price: " << potion->GetBasePrice() << " G\n";
    std::cout << "  ------------------------------------------------------------\n";
}

// ========================================
// SALE REWARD BREAKDOWN
// ========================================
void ShopRenderer::ShowSaleRewards(const SaleRewards& rewards) const
{
    if (!rewards.valid) { return; }

    std::cout << "  Base price: " << rewards.basePrice << " G\n";
    std::cout << "  Tip (" << rewards.tipPercent << "%): +"
        << rewards.tipGold << " G\n";
    std::cout << "  Total payment: +" << rewards.totalGold << " G\n";

    std::ios::fmtflags flags = std::cout.flags();

    std::cout << std::showpos
        << "  Reputation from wait time: " << rewards.patienceReputation << "\n"
        << "  Reputation from quality:   " << rewards.qualityReputation << "\n"
        << "  Reputation reward: " << rewards.reputationChange << "\n";

    std::cout.flags(flags);
}

// ========================================
// SALE RESULT
// ========================================
void ShopRenderer::ShowSaleResult(const OrderSaleResult& sale,
    const SaleRewards& rewards, int actualReputation,
    const OrderManager& orders, const GameData& gameData, int serviceTime) const
{
    const Customer* customer = orders.GetCustomer(sale.customerId);
    const Potion* potion = gameData.GetPotion(sale.potionId);

    std::cout << "  ============================================================\n";
    std::cout << "                        ORDER COMPLETE\n";
    std::cout << "  ============================================================\n";
    std::cout << "  Customer: " << (customer ? customer->GetName() : "Unknown") << "\n";
    std::cout << "  Potion: " << (potion ? potion->GetName() : "Unknown")
        << " #" << sale.bottleId << "\n";
    std::cout << "  Quality: " << (sale.quality >= 85 ? ConsoleStyle::Green() : sale.quality >= 50 ? ConsoleStyle::Gold() : ConsoleStyle::Red()) << sale.quality << "%" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Patience at delivery: " << sale.remainingPatience
        << " / " << sale.totalPatience << " min\n";
    ShowSaleRewards(rewards);

    std::ios::fmtflags flags = std::cout.flags();
    std::cout << "  Actual reputation change: " << std::showpos
        << actualReputation << "\n";
    std::cout.flags(flags);
    std::cout << "  Time spent: " << serviceTime << " minutes\n";
    std::cout << "  ============================================================\n";
}

// ========================================
// SHOP LEVEL UP
// ========================================
void ShopRenderer::ShowLevelUp(int oldLevel, int newLevel) const
{
    std::cout << "\n  ====================== LEVEL UP! ===========================\n";
    std::cout << "  Shop Level " << oldLevel << " -> " << newLevel << "\n";
    std::cout << "  " << ReputationManager::GetLevelName(newLevel) << "\n";
    std::cout << "  Counter capacity: " << OrderManager::GetCapacity(newLevel) << "\n";
    std::cout << "  Customer arrival and potion demand settings upgraded.\n";
    std::cout << "  ============================================================\n";
}

// ========================================
// SEED SUPPLIER DISPLAY
// ========================================
void ShopRenderer::ShowSupplierInfo() const
{
    std::cout << ConsoleStyle::Cyan() << "  -------------------- SEED SUPPLIER ------------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Common seeds:   Shop Level 1\n";
    std::cout << "  Uncommon seeds: Shop Level 2\n";
    std::cout << "  Rare seeds:     Shop Level 3\n";
    std::cout << "  Up to " << SeedSupplier::MAX_PURCHASE_QUANTITY
        << " seeds per purchase.\n";
    std::cout << "  Each purchase takes " << SeedSupplier::PURCHASE_TIME
        << " minutes.\n";
    std::cout << "  ------------------------------------------------------------\n";
}

void ShopRenderer::ShowSupplierDetails(const Ingredient& ingredient,
    const Inventory& inventory, int shopLevel, int gold) const
{
    int requiredLevel = SeedSupplier::GetRequiredLevel(ingredient.GetRarity());
    std::cout << ConsoleStyle::Cyan() << "  ------------------- SEED DETAILS --------------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  " << ingredient.GetName() << " - "
        << ingredient.GetRarityName() << "\n";
    std::cout << "  Growth time: " << ingredient.GetGrowthTime() << " minutes\n";
    std::cout << "  Harvest yield: " << ingredient.GetHarvestYield() << "\n";
    std::cout << "  Price per seed: " << ingredient.GetSeedCost() << " G\n";
    std::cout << "  Seeds owned: " << inventory.GetSeedQuantity(ingredient.GetId()) << "\n";
    std::cout << "  Ingredients owned: "
        << inventory.GetIngredientQuantity(ingredient.GetId()) << "\n";
    std::cout << "  Required shop level: " << requiredLevel << "\n";
    std::cout << "  Available gold: " << gold << " G\n";
    std::cout << "  Maximum purchase: "
        << SeedSupplier::GetMaxPurchasable(ingredient, inventory, shopLevel, gold)
        << " seed(s)\n";
    std::cout << "  ------------------------------------------------------------\n";
}

void ShopRenderer::ShowSeedPurchasePreview(const Ingredient& ingredient,
    int quantity, int gold) const
{
    int total = ingredient.GetSeedCost() * quantity;
    std::cout << "  PURCHASE PREVIEW\n";
    std::cout << "  Quantity: " << quantity << "\n";
    std::cout << "  Total cost: " << total << " G\n";
    std::cout << "  Gold after purchase: " << gold - total << " G\n";
    std::cout << "  Time: " << SeedSupplier::PURCHASE_TIME << " minutes\n";
}

void ShopRenderer::ShowSeedPurchaseResult(const Ingredient& ingredient,
    const SeedPurchaseResult& result, const Inventory& inventory) const
{
    std::cout << ConsoleStyle::Cyan() << "  ================= PURCHASE COMPLETE =======================" << ConsoleStyle::Reset() << "\n";
    std::cout << "  " << ingredient.GetName() << " seeds x" << result.quantity << "\n";
    std::cout << "  Gold spent: " << ConsoleStyle::Red() << "-" << result.totalCost << " G" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Gold remaining: " << ConsoleStyle::Gold() << result.goldRemaining << " G" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Seeds in storage: "
        << inventory.GetSeedQuantity(result.ingredientId) << "\n";
    std::cout << "  Time spent: " << SeedSupplier::PURCHASE_TIME << " minutes\n";
    std::cout << "  ============================================================\n";
}

// ========================================
// GARDEN STATION
// ========================================

void ShopRenderer::ShowGarden(
    const Garden& garden,
    const GameData& gameData,
    const GridMenu* selection
) const
{
    std::cout << ConsoleStyle::Cyan() << "  ----------------------- GARDEN -----------------------------" << ConsoleStyle::Reset() << "\n\n";

    const int cellWidth = 24;
    const int columns = selection != nullptr ? selection->GetColumnCount() : 2;

    const std::vector<GardenPlot>& plots =
        garden.GetPlots();

    int plotCount = garden.GetPlotCount();

    std::string border = "+";
    for (int column = 0; column < columns; column++)
    {
        border += std::string(cellWidth, '-') + "+";
    }

    for (int row = 0; row < plotCount; row += columns)
    {
        std::cout << "      " << border << "\n";

        // Each plot contains five lines
        for (int line = 0; line < (selection != nullptr ? 6 : 5); line++)
        {
            std::cout << "      |";

            for (int column = 0; column < columns; column++)
            {
                int index = row + column;

                std::string content;
                const char* cellColor = "";

                if (index < plotCount)
                {
                    const GardenPlot& plot = plots[index];

                    const Ingredient* ingredient =
                        gameData.GetIngredient(
                            plot.GetIngredientId()
                        );

                    bool mature =
                        ingredient != nullptr &&
                        plot.IsMature(
                            ingredient->GetGrowthTime()
                        );

                    if (selection != nullptr && index == selection->GetSelectedIndex())
                        cellColor = ConsoleStyle::Cyan();
                    else if (mature) cellColor = ConsoleStyle::Green();
                    else if (plot.IsEmpty()) cellColor = ConsoleStyle::Dim();
                    else if (line == 1 || line == 3) cellColor = ConsoleStyle::Gold();

                    switch (line)
                    {
                    case 0:
                        content = "PLOT " +
                            std::to_string(plot.GetPlotId());
                        if (selection != nullptr && index == selection->GetSelectedIndex())
                        {
                            content = ">> " + content + " <<";
                        }
                        break;

                    case 1:
                        if (plot.IsEmpty())
                        {
                            content = ".";
                        }
                        else if (mature)
                        {
                            content = "\\*/";
                        }
                        else
                        {
                            content = "\\|/";
                        }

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
                        if (mature)
                        {
                            content = "READY TO HARVEST";
                        }
                        else if (ingredient != nullptr)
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
                    case 5:
                        content = selection->IsEnabled(index) ? "Selectable" : "Unavailable";
                        break;
                    }
                }

                std::cout << cellColor << CenterText(content, cellWidth)
                    << ConsoleStyle::Reset();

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
        << "\n";

    std::cout << "  Mature Crops: "
        << garden.GetMaturePlotCount(gameData)
        << "\n\n";

    std::cout << "  Plants grow whenever time advances.\n";
    std::cout << "  Harvest mature crops to collect ingredients.\n\n";

    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// BREWING STATION
// ========================================

void ShopRenderer::ShowBrewing(const BrewingStation& brewing, const GameData& gameData) const
{
    std::cout << ConsoleStyle::Cyan() << "  ---------------- BREWING ----------------" << ConsoleStyle::Reset() << "\n";
    BrewingState state = brewing.GetState();
    if (state == BrewingState::Brewing)
        std::cout << R"(                  (  )   ~
                 (  (   ) )
                  o  O  o
)";
    else
        std::cout << "\n\n\n";
    std::cout << R"(             .-----------------.
          .-'                   '-.
         (_________________________)
          /                       \
      O==|                         |==O
          \                       /
           '._                 _.'
              '---------------'
               /_/         \_\
)";
    std::cout << "  Status: " << (state == BrewingState::Idle ? ConsoleStyle::Dim() :
        state == BrewingState::Preparing ? ConsoleStyle::Gold() : ConsoleStyle::Purple())
        << (state == BrewingState::Idle ? "Idle" : state == BrewingState::Preparing ? "Preparing" : "Brewing")
        << ConsoleStyle::Reset() << '\n';
    const Potion* potion = gameData.GetPotion(brewing.GetPotionId());
    if (!potion) { std::cout << "  Select a recipe to begin.\n"; return; }
    std::cout << "  Target: " << potion->GetName() << '\n';
    std::cout << "  Ingredients: " << brewing.GetAddedIngredientCount() << " / "
        << BrewingStation::GetRequiredIngredientCount(*potion) << "\n";
    if (state == BrewingState::Preparing)
        std::cout << "  " << ConsoleStyle::Gold() << "Brewing starts when all slots are filled."
        << ConsoleStyle::Reset() << "\n";
    std::cout << "  Recipe (added / required):\n";
    for (const RecipeIngredient& item : potion->GetRecipe())
    {
        const Ingredient* ingredient = gameData.GetIngredient(item.ingredientId);
        if (ingredient)
        {
            int added = brewing.GetIngredientQuantity(item.ingredientId);
            std::cout << "    " << ingredient->GetName() << ": "
                << (added == item.quantity ? ConsoleStyle::Green() : added > item.quantity ? ConsoleStyle::Red() : ConsoleStyle::Gold())
                << added << " / " << item.quantity << ConsoleStyle::Reset() << '\n';
        }
    }
    for (const RecipeIngredient& item : brewing.GetContents())
    {
        bool required = false;
        for (const RecipeIngredient& requirement : potion->GetRecipe())
            if (requirement.ingredientId == item.ingredientId) required = true;
        const Ingredient* ingredient = gameData.GetIngredient(item.ingredientId);
        if (!required && ingredient) std::cout << "    " << ingredient->GetName() << ": " << item.quantity << " (extra)\n";
    }
    bool exact = brewing.MatchesRecipe(*potion);
    std::cout << "  Recipe match: " << (exact ? ConsoleStyle::Green() : ConsoleStyle::Gold())
        << (exact ? "Exact" : "Incomplete or incorrect") << ConsoleStyle::Reset() << '\n';
    std::cout << "  Ideal duration: " << potion->GetBrewingTime() << " min\n";
    if (!brewing.GetContents().empty())
        std::cout << "  Preparation quality: " << brewing.GetPreparationScore() << "%\n";
    if (state == BrewingState::Brewing)
    {
        int elapsed = brewing.GetElapsedMinutes();
        int ideal = potion->GetBrewingTime();
        std::cout << "  Progress: " << (elapsed > ideal ? ConsoleStyle::Red() :
            elapsed == ideal ? ConsoleStyle::Green() : ConsoleStyle::Purple())
            << CreateProgressBar(elapsed, ideal, 20) << " " << elapsed << " / " << ideal
            << " min" << ConsoleStyle::Reset() << "\n";
        if (brewing.GetHalfwayScore() >= 0)
            std::cout << "  Halfway stir: " << brewing.GetHalfwayScore() << "%\n";
        else if (brewing.CanStir(*potion))
            std::cout << "  " << ConsoleStyle::Gold() << "[!] Stir now! Optimal through minute "
            << BrewingStation::GetHalfwayMinute(*potion) + 5 << ConsoleStyle::Reset() << "\n";
        else
            std::cout << "  Stir at minute " << BrewingStation::GetHalfwayMinute(*potion) << "\n";
        if (elapsed >= ideal)
            std::cout << "  " << (elapsed == ideal ? ConsoleStyle::Green() : ConsoleStyle::Red())
            << (elapsed == ideal ? "Ideal duration reached" : "Overbrewed by " + std::to_string(elapsed - ideal) + " min")
            << " - ready to bottle." << ConsoleStyle::Reset() << "\n";
    }
}

void ShopRenderer::ShowRecipe(const Potion& potion, const GameData& gameData, const Inventory& inventory) const
{
    std::cout << "  " << potion.GetName() << " - " << potion.GetRarityName() << '\n';
    std::cout << "  " << potion.GetDescription() << '\n';
    std::cout << "  Required ingredients (owned / required):\n";
    for (const RecipeIngredient& item : potion.GetRecipe())
    {
        const Ingredient* ingredient = gameData.GetIngredient(item.ingredientId);
        if (ingredient) std::cout << "    " << ingredient->GetName() << ": " << inventory.GetIngredientQuantity(item.ingredientId) << " / " << item.quantity << '\n';
    }
    std::cout << "  Brew time: " << potion.GetBrewingTime() << " min\n";
    std::cout << "  Base price: " << potion.GetBasePrice() << " G\n";
}


// ========================================
// STORAGE STATION
// ========================================

void ShopRenderer::ShowStorage(
    const GameData& gameData,
    const Inventory& inventory
) const
{
    std::cout << ConsoleStyle::Cyan() << "  ---------------------- STORAGE -----------------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  SEEDS AND INGREDIENTS\n";
    std::cout << "  " << std::left
        << std::setw(20) << "Ingredient"
        << std::setw(12) << "Rarity"
        << std::right << std::setw(8) << "Seeds"
        << std::setw(12) << "Harvested" << "\n";

    bool hasIngredients = false;
    for (const InventoryItem& item : inventory.GetItems())
    {
        if (item.seedQuantity == 0 && item.ingredientQuantity == 0)
            continue;

        const Ingredient* ingredient = gameData.GetIngredient(item.ingredientId);
        if (!ingredient) continue;

        hasIngredients = true;
        std::cout << "  " << std::left
            << std::setw(20) << ingredient->GetName()
            << (ingredient->GetRarity() == Rarity::Common ? "" :
                ingredient->GetRarity() == Rarity::Uncommon ? ConsoleStyle::Green() : ConsoleStyle::Purple())
            << std::setw(12) << ingredient->GetRarityName() << ConsoleStyle::Reset()
            << std::right
            << std::setw(8) << (item.seedQuantity > 0 ? std::to_string(item.seedQuantity) : "-")
            << std::setw(12) << (item.ingredientQuantity > 0 ? std::to_string(item.ingredientQuantity) : "-")
            << "\n";
    }
    if (!hasIngredients) std::cout << "  No seeds or ingredients in storage.\n";
    std::cout << "  Total Seeds: " << inventory.GetTotalSeeds()
        << " | Total Ingredients: " << inventory.GetTotalIngredients() << "\n";

    std::cout << "  ------------------------------------------------------------\n";
    std::cout << "  FINISHED POTIONS (" << inventory.GetTotalPotions() << ")\n";
    if (inventory.GetPotions().empty())
    {
        std::cout << "  No finished potions in storage.\n";
    }
    else
    {
        std::cout << "  " << std::left << std::setw(8) << "Bottle"
            << std::setw(28) << "Potion" << std::right
            << std::setw(10) << "Quality" << "\n";
        for (const PotionInstance& bottle : inventory.GetPotions())
        {
            const Potion* potion = gameData.GetPotion(bottle.potionId);
            if (!potion) continue;
            std::cout << "  " << std::left
                << std::setw(8) << ("#" + std::to_string(bottle.instanceId))
                << std::setw(28) << potion->GetName()
                << std::right << (bottle.quality >= 85 ? ConsoleStyle::Green() :
                    bottle.quality >= 50 ? ConsoleStyle::Gold() : ConsoleStyle::Red())
                << std::setw(10) << (std::to_string(bottle.quality) + "%")
                << ConsoleStyle::Reset() << "\n";
        }
    }
    std::cout << "  ------------------------------------------------------------\n";
}


// ========================================
// STATION NAVIGATION
// ========================================

void ShopRenderer::ShowStationNavigation() const
{
    std::cout << "\n  " << ConsoleStyle::Cyan() << "ACTIONS" << ConsoleStyle::Reset() << "\n";
}


// ========================================
// INGREDIENT SELECTION
// ========================================

void ShopRenderer::ShowIngredientSelection(
    const GameData& gameData
) const
{
    std::cout << ConsoleStyle::Cyan() << "  ---------------- INSPECT INGREDIENT ------------------------" << ConsoleStyle::Reset() << "\n\n";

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
    std::cout << ConsoleStyle::Cyan() << "  ---------------- INGREDIENT DETAILS ------------------------" << ConsoleStyle::Reset() << "\n\n";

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

    std::cout << ConsoleStyle::Cyan() << "  ------------------- YOUR INVENTORY -------------------------" << ConsoleStyle::Reset() << "\n\n";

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
    std::cout << ConsoleStyle::Cyan() << "  --------------------- SELECT PLOT --------------------------" << ConsoleStyle::Reset() << "\n\n";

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
                std::cout << ingredient->GetName();

                if (plot.IsMature(
                    ingredient->GetGrowthTime()
                ))
                {
                    std::cout << " (Ready to Harvest)";
                }
                else
                {
                    std::cout << " (Growing)";
                }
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
    std::cout << ConsoleStyle::Cyan() << "  --------------------- SELECT SEED --------------------------" << ConsoleStyle::Reset() << "\n\n";

    std::cout << "  Planting in Plot "
        << plotId
        << "\n\n";

    std::cout << "  Planting Time: 5 minutes\n\n";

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
// HARVEST SELECTION
// ========================================

void ShopRenderer::ShowHarvestSelection(
    const Garden& garden,
    const GameData& gameData
) const
{
    std::cout << ConsoleStyle::Cyan() << "  -------------------- HARVEST CROP --------------------------" << ConsoleStyle::Reset() << "\n\n";

    std::cout << "  Select a mature crop to harvest.\n";
    std::cout << "  Harvesting Time: 5 minutes\n\n";

    std::cout << "  "
        << std::left
        << std::setw(10) << "Plot"
        << std::setw(20) << "Ingredient"
        << std::right
        << std::setw(10) << "Yield"
        << std::setw(15) << "Status"
        << "\n";

    std::cout << "  ------------------------------------------------------------\n";

    for (const GardenPlot& plot : garden.GetPlots())
    {
        // Skip empty plots
        if (plot.IsEmpty())
        {
            continue;
        }

        const Ingredient* ingredient =
            gameData.GetIngredient(plot.GetIngredientId());

        // Skip invalid ingredients
        if (ingredient == nullptr)
        {
            continue;
        }

        // Skip immature crops
        if (!plot.IsMature(ingredient->GetGrowthTime()))
        {
            continue;
        }

        std::cout << "  "
            << std::left
            << std::setw(10) << plot.GetPlotId()
            << std::setw(20) << ingredient->GetName()
            << std::right
            << std::setw(10) << ingredient->GetHarvestYield()
            << std::setw(15) << "Ready"
            << "\n";
    }

    std::cout << "  ------------------------------------------------------------\n\n";

    std::cout << "  Mature Crops: "
        << garden.GetMaturePlotCount(gameData)
        << "\n\n";

    std::cout << "  0. Cancel\n\n";
    std::cout << "  ------------------------------------------------------------\n\n";
}


// ========================================
// EXIT CONFIRMATION
// ========================================

void ShopRenderer::ShowExitConfirmation() const
{
    std::cout << "\n  Return to the main menu?\n";
    std::cout << "  Save to keep your progress, or return without saving.\n";
    std::cout << "  Saving replaces your previous save slot.\n\n";


}
void ShopRenderer::ShowBrewResult(const Potion& potion, const BrewingResult& result, int instanceId) const
{
    std::cout << ConsoleStyle::Cyan() << "  ================= BREW COMPLETE =================" << ConsoleStyle::Reset() << "\n";
    std::cout << "  " << potion.GetName() << "\n\n";
    const char* labels[] = { "Preparation", "Halfway stir", "Final stir", "Recipe accuracy", "Duration accuracy" };
    int scores[] = { result.preparation, result.halfway, result.finalStir, result.recipeAccuracy, result.durationAccuracy };
    for (int i = 0; i < 5; ++i)
        std::cout << "  " << std::left << std::setw(20) << labels[i] << CreateProgressBar(scores[i], 100, 20) << " " << scores[i] << "%\n";
    const char* grade = result.quality >= 95 ? "MASTERWORK" : result.quality >= 85 ? "EXCELLENT" : result.quality >= 70 ? "GOOD" : result.quality >= 50 ? "AVERAGE" : result.quality >= 25 ? "POOR" : "RUINED";
    std::cout << "\n  " << (result.quality >= 85 ? ConsoleStyle::Green() :
        result.quality >= 50 ? ConsoleStyle::Gold() : ConsoleStyle::Red())
        << "FINAL QUALITY: " << result.quality << "% - " << grade << ConsoleStyle::Reset() << "\n";
    std::cout << "  Bottle #" << instanceId << " added to Storage.\n";
}

// ========================================
// END-OF-DAY REPORT
// ========================================
void ShopRenderer::ShowDailyReport(const DaySummary& summary) const
{
    std::cout << "  ============================================================\n";
    std::cout << "                 DAY " << summary.day << " - DAILY REPORT\n";
    std::cout << "  ============================================================\n";

    std::cout << "  FINANCES\n";
    std::cout << "  Opening balance:   " << summary.openingGold << " G\n";
    std::cout << "  Potion sales:     +" << summary.salesGold << " G\n";
    std::cout << "  Tips:             +" << summary.tipsGold << " G\n";
    std::cout << "  Seed expenses:    -" << summary.seedExpenses << " G ("
        << summary.seedsPurchased << " seeds)\n";
    std::cout << "  Upgrade expenses: -" << summary.upgradeExpenses << " G ("
        << summary.upgradesPurchased << " upgrades)\n";
    std::cout << "  Net cash change:   " << (summary.GetNetGold() >= 0 ? ConsoleStyle::Green() : ConsoleStyle::Red())
        << std::showpos << summary.GetNetGold() << std::noshowpos << " G" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Closing balance:   " << ConsoleStyle::Gold() << summary.closingGold
        << " G" << ConsoleStyle::Reset() << "\n";

    std::cout << "  ------------------------------------------------------------\n";
    std::cout << "  CUSTOMER SERVICE\n";
    std::cout << "  Arrived: " << summary.customersArrived
        << "  |  Served: " << summary.customersServed << "\n";
    std::cout << "  Lost patience: " << summary.customersExpired
        << "  |  Left at closing: " << summary.customersLeftAtClosing << "\n";

    std::cout << "  Orders fulfilled: ";
    if (summary.customersArrived > 0)
        std::cout << summary.GetServiceRate() << "%\n";
    else
        std::cout << "N/A\n";

    std::cout << "  Average potion quality: ";
    if (summary.customersServed > 0)
        std::cout << summary.GetAverageQuality() << "%\n";
    else
        std::cout << "N/A\n";

    std::cout << "  ------------------------------------------------------------\n";
    std::cout << "  SHOP PROGRESSION\n";
    std::cout << "  Reputation: " << summary.openingReputation << " -> "
        << summary.closingReputation << " ("
        << (summary.GetReputationChange() >= 0 ? ConsoleStyle::Green() : ConsoleStyle::Red())
        << std::showpos << summary.GetReputationChange() << std::noshowpos
        << ConsoleStyle::Reset() << ")\n";
    std::cout << "  Shop level: " << summary.openingLevel << " -> "
        << summary.closingLevel << "\n";
    if (summary.closingLevel > summary.openingLevel)
    {
        std::cout << "  " << ConsoleStyle::Green() << "New shop level unlocked!"
            << ConsoleStyle::Reset() << "\n";
    }
    std::cout << "  ============================================================\n";
    std::cout << "  Next day: 7 AM | Crops grow; brewing pauses overnight.\n";
}

// ========================================
// DEMAND FORECAST
// ========================================
void ShopRenderer::ShowDemandForecast(const DemandForecast& forecast,
    const GameData& gameData, const Inventory& inventory,
    int shopLevel, bool tomorrow) const
{
    std::cout << ConsoleStyle::Cyan() << "  -------------------- DEMAND FORECAST -----------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  " << (tomorrow ? "TOMORROW" : "TODAY")
        << " - DAY " << forecast.GetDay() << "\n";
    std::cout << "  Featured recipes are more likely, not guaranteed.\n";
    std::cout << "  Odds below are shares WITHIN each rarity.\n";
    std::cout << "  ------------------------------------------------------------\n";

    bool found = false;
    for (int id : forecast.GetFeaturedPotionIds())
    {
        const Potion* potion = gameData.GetPotion(id);
        if (potion == nullptr ||
            OrderManager::GetRarityWeight(potion->GetRarity(), shopLevel) == 0)
        {
            continue;
        }

        found = true;
        std::cout << "  " << potion->GetRarityName() << ": " << ConsoleStyle::Green()
            << potion->GetName() << ConsoleStyle::Reset() << " (" << forecast.GetRarityShare(*potion, gameData.GetPotions())
            << "% of tier)\n";

        // Calculate how many complete recipes the current raw stock supports.
        // Shared ingredients are counted separately for each recipe.
        int craftable = 0;
        if (!potion->GetRecipe().empty())
        {
            craftable = (std::numeric_limits<int>::max)();
            for (const RecipeIngredient& item : potion->GetRecipe())
            {
                if (item.quantity <= 0) { craftable = 0; break; }
                craftable = (std::min)(craftable,
                    inventory.GetIngredientQuantity(item.ingredientId) / item.quantity);
            }
        }

        std::cout << "    Finished stock: " << inventory.GetPotionQuantity(id)
            << " | Ingredients for: " << craftable << " more\n";

        std::cout << "    Recipe: ";
        bool first = true;
        for (const RecipeIngredient& item : potion->GetRecipe())
        {
            if (!first) { std::cout << ", "; }
            const Ingredient* ingredient = gameData.GetIngredient(item.ingredientId);
            std::cout << item.quantity << "x "
                << (ingredient ? ingredient->GetName() : "Unknown");
            first = false;
        }
        std::cout << "\n";
    }

    if (!found)
        std::cout << "  No featured recipes available at this shop level.\n";

    std::cout << "  ------------------------------------------------------------\n";
    std::cout << "  Ingredient estimates are per recipe, not combined.\n";
    std::cout << "  New tiers appear as your shop level increases.\n";
    std::cout << "  Viewing forecasts does not advance time.\n";
}

// ========================================
// SHOP UPGRADE DISPLAY
// ========================================
void ShopRenderer::ShowUpgradeDetails(const UpgradeDefinition* upgrade,
    const UpgradeManager& upgrades, int shopLevel, int gold,
    bool canSpendTime) const
{
    std::cout << ConsoleStyle::Cyan() << "  ---------------------- SHOP UPGRADES ----------------------" << ConsoleStyle::Reset() << "\n";
    std::cout << "  Owned: " << upgrades.GetOwnedUpgrades().size() << " / "
        << UpgradeManager::GetDefinitions().size() << "\n";
    std::cout << "  Automated QTE score: " << UpgradeManager::AUTOMATED_SCORE
        << "%\n";
    std::cout << "  Upgrades are permanent; each covers one rarity only.\n";
    std::cout << "  ------------------------------------------------------------\n";

    if (upgrade == nullptr)
    {
        std::cout << "  Select an upgrade to see its benefits and requirements.\n";
        return;
    }

    std::cout << "  " << upgrade->name << "\n";
    std::cout << "  " << upgrade->description << "\n";
    std::cout << "  Required shop level: " << upgrade->requiredLevel << "\n";

    if (upgrades.IsOwned(upgrade->id))
    {
        std::cout << "  Status: OWNED - "
            << (upgrades.IsEnabled(upgrade->id) ? "AUTOMATIC" : "MANUAL")
            << "\n";
        std::cout << "  Enter to toggle automation for free.\n";
    }
    else
    {
        std::cout << "  Purchase price: " << upgrade->price << " G\n";
        std::cout << "  Gold available: " << gold << " G\n";
        std::cout << "  Installation time: " << UpgradeManager::PURCHASE_TIME
            << " minutes\n";

        if (shopLevel < upgrade->requiredLevel)
            std::cout << "  Status: " << ConsoleStyle::Gold() << "LOCKED - increase shop level." << ConsoleStyle::Reset() << "\n";
        else if (gold < upgrade->price)
            std::cout << "  Status: " << ConsoleStyle::Red() << "NOT ENOUGH GOLD" << ConsoleStyle::Reset() << "\n";
        else if (!canSpendTime)
            std::cout << "  Status: NOT ENOUGH TIME TODAY\n";
        else
        {
            std::cout << "  Status: " << ConsoleStyle::Green() << "AVAILABLE" << ConsoleStyle::Reset() << "\n";
            std::cout << "  Gold after purchase: " << gold - upgrade->price << " G\n";
        }
    }

    std::cout << "  ------------------------------------------------------------\n";
    std::cout << "  You still choose when to add, stir and bottle.\n";
    std::cout << "  Recipe accuracy and brewing-time penalties still apply.\n";
}

void ShopRenderer::ShowUpgradeReceipt(const UpgradeDefinition& upgrade,
    const UpgradePurchaseResult& result) const
{
    std::cout << ConsoleStyle::Cyan() << "  ================= UPGRADE PURCHASED =================" << ConsoleStyle::Reset() << "\n";
    std::cout << "  " << upgrade.name << "\n";
    std::cout << "  " << upgrade.description << "\n";
    std::cout << "  Paid: " << result.totalCost << " G\n";
    std::cout << "  Remaining gold: " << result.goldRemaining << " G\n";
    std::cout << "  " << UpgradeManager::PURCHASE_TIME << " minutes have passed.\n";
    std::cout << "  Automation enabled. Toggle it in Shop Upgrades.\n";
}
