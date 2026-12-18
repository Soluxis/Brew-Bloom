#include "ShopManager.h"
#include "InputManager.h"
#include "GridMenu.h"
#include "QuickTimeEvent.h"
#include "ConsoleStyle.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <vector>
#include <limits>
#include <utility>

// ========================================
// HORIZONTAL CONSOLE LAYOUT
// ========================================
namespace
{
    // Restore the console stream even if rendering throws an exception.
    class ConsoleCapture
    {
    private:
        std::ostringstream mBuffer;
        std::streambuf* mPrevious;
        std::ios::fmtflags mFlags;
        char mFill;

    public:
        ConsoleCapture()
            : mPrevious(std::cout.rdbuf(mBuffer.rdbuf())),
            mFlags(std::cout.flags()), mFill(std::cout.fill()) {
        }

        ~ConsoleCapture()
        {
            std::cout.rdbuf(mPrevious);
            std::cout.flags(mFlags);
            std::cout.fill(mFill);
        }

        std::string GetText() const { return mBuffer.str(); }
    };

    std::string CaptureOutput(const std::function<void()>& render)
    {
        ConsoleCapture capture;
        render();
        return capture.GetText();
    }

    std::vector<std::string> GetPanelLines(const std::string& text)
    {
        std::vector<std::string> lines;
        std::istringstream stream(text);
        std::string line;
        while (std::getline(stream, line))
        {
            // Remove empty spacer lines to keep panels compact.
            if (line.find_first_not_of(" \t\r") != std::string::npos)
            {
                lines.push_back(line);
            }
        }
        return lines;
    }

    void ShowPanels(const std::string& leftText,
        const std::string& rightText)
    {
        const auto left = GetPanelLines(leftText);
        const auto right = GetPanelLines(rightText);
        std::size_t leftWidth = 64;
        for (const std::string& line : left)
        {
            leftWidth = (std::max)(leftWidth, ConsoleStyle::VisibleWidth(line));
        }
        const std::size_t rows = std::max(left.size(), right.size());
        for (std::size_t i = 0; i < rows; ++i)
        {
            const std::string line = i < left.size() ? left[i] : "";
            std::cout << line << ConsoleStyle::Reset()
                << std::string(leftWidth - ConsoleStyle::VisibleWidth(line), ' ')
                << ConsoleStyle::Dim() << " | " << ConsoleStyle::Reset();
            if (i < right.size()) { std::cout << right[i] << ConsoleStyle::Reset(); }
            std::cout << '\n';
        }
    }
}

// ========================================
// CONSTRUCTOR
// ========================================
ShopManager::ShopManager()
    : mGold(100), mDay(1),
    mCurrentTime(DAY_START), mCurrentStation(Station::Counter)
{
    mInventory.Initialize(mGameData);
    mGarden.Initialize(4);
}

// ========================================
// RUN
// ========================================
void ShopManager::Run()
{
    ConsoleStyle::Initialize();
    MainMenu();
}

// ========================================
// RUN INTERACTIVE MENU
// ========================================
int ShopManager::RunMenu(Menu& menu,
    const std::function<void()>& renderScreen, int cancelId,
    const std::function<void(int)>& renderDetails, bool sideBySide,
    bool showStationNavigation)
{
    if (!menu.HasSelection())
    {
        return cancelId;
    }
    bool needsRedraw = true;
    while (true)
    {
        if (needsRedraw)
        {
            mRenderer.ClearScreen();
            renderScreen();
            if (sideBySide)
            {
                const std::string left = CaptureOutput([&]()
                    {
                        if (renderDetails) { renderDetails(menu.GetSelectedId()); }
                    });
                const std::string right = CaptureOutput([&]()
                    {
                        if (showStationNavigation) { mRenderer.ShowStationNavigation(); }
                        mRenderer.ShowMenu(menu);
                    });
                ShowPanels(left, right);
            }
            else
            {
                mRenderer.ShowMenu(menu);
                if (renderDetails) { renderDetails(menu.GetSelectedId()); }
            }
            std::cout << "\n  Up/Down or W/S: Navigate | Enter: Select | Escape: Back/Exit | [--]: Unavailable\n";
            std::cout << std::flush;
            needsRedraw = false;
        }
        InputAction action = InputManager::GetInputAction();
        if (action == InputAction::Cancel)
        {
            return cancelId;
        }
        int previousIndex = menu.GetSelectedIndex();
        if (menu.HandleInput(action))
        {
            return menu.GetSelectedId();
        }
        if (previousIndex != menu.GetSelectedIndex())
        {
            needsRedraw = true;
        }
    }
}

// ========================================
// MAIN MENU
// ========================================
void ShopManager::MainMenu()
{
    bool running = true;
    while (running)
    {
        // Rebuild after returning from a game so Continue reflects new saves.
        Menu menu;
        menu.AddOption(1, "[+] New Game");
        menu.AddOption(2, "[>] Continue Game",
            SaveManager::HasSave(SaveManager::DEFAULT_FILENAME));
        menu.AddOption(3, "[?] How to Play");
        menu.AddOption(0, "[<] Exit");

        int choice = RunMenu(menu, [this]()
            {
                mRenderer.ShowMainMenu();
            }, 0);
        switch (choice)
        {
        case 1: StartNewGame(); break;
        case 2: ContinueGame(); break;
        case 3:
            mRenderer.ClearScreen();
            mRenderer.ShowHowToPlay();
            InputManager::WaitForEnter();
            break;
        case 0: running = false; break;
        }
    }
    mRenderer.ClearScreen();
    mRenderer.ShowMessage("Thank you for playing Brew & Bloom!");
}

// ========================================
// START NEW GAME
// ========================================
void ShopManager::StartNewGame()
{
    mGold = 100;
    mDay = 1;
    mReputation.Reset();
    mUpgrades.Reset();
    mRecentDepartureReputation = 0;
    mCurrentTime = DAY_START;
    mCurrentStation = Station::Counter;
    mInventory.Reset();
    mBrewing.Reset();
    mOrders.Reset();
    mOrders.PrepareForecasts(mDay, mGameData.GetPotions());
    mRecentOrderUpdate = OrderUpdateResult{};
    mGarden.Initialize(4);
    mInventory.AddSeeds(1, 3);
    mInventory.AddSeeds(2, 2);
    mInventory.AddSeeds(3, 2);
    mDailyReport.BeginDay(mDay, mGold, mReputation.GetReputation(),
        mReputation.GetShopLevel());
    ShopLoop();
}

// ========================================
// SAVE AND LOAD
// ========================================
bool ShopManager::SaveGame()
{
    SavedGame snapshot;
    snapshot.day = mDay;
    snapshot.currentTime = mCurrentTime;
    snapshot.gold = mGold;
    snapshot.station = static_cast<int>(mCurrentStation);
    snapshot.inventory = mInventory;
    snapshot.garden = mGarden;
    snapshot.brewing = mBrewing;
    snapshot.orders = mOrders;
    snapshot.reputation = mReputation;
    snapshot.report = mDailyReport;
    snapshot.upgrades = mUpgrades;

    std::string error;
    bool saved = SaveManager::Save(snapshot, mGameData,
        SaveManager::DEFAULT_FILENAME, error);
    mRenderer.ClearScreen();
    mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
    mRenderer.ShowMessage(saved ? "Game saved successfully." :
        "Unable to save: " + error);
    InputManager::WaitForEnter();
    return saved;
}

void ShopManager::ContinueGame()
{
    SavedGame snapshot;
    std::string error;
    if (!SaveManager::Load(SaveManager::DEFAULT_FILENAME, mGameData,
        snapshot, error))
    {
        mRenderer.ClearScreen();
        mRenderer.ShowMessage("Unable to load: " + error);
        InputManager::WaitForEnter();
        return;
    }

    mDay = snapshot.day;
    mCurrentTime = snapshot.currentTime;
    mGold = snapshot.gold;
    mCurrentStation = static_cast<Station>(snapshot.station);
    mInventory = std::move(snapshot.inventory);
    mGarden = std::move(snapshot.garden);
    mBrewing = std::move(snapshot.brewing);
    // Older saves may contain a complete recipe still waiting for Start Brewing.
    const Potion* loadedRecipe = mGameData.GetPotion(mBrewing.GetPotionId());
    if (loadedRecipe != nullptr) { mBrewing.StartWhenReady(*loadedRecipe); }
    mOrders = std::move(snapshot.orders);
    mReputation = snapshot.reputation;
    mDailyReport = snapshot.report;
    mUpgrades = std::move(snapshot.upgrades);

    // Old transient arrival notifications don't affect gameplay.
    mRecentOrderUpdate = OrderUpdateResult{};
    mRecentDepartureReputation = 0;

    ShopLoop();
}

// ========================================
// SHOP LOOP
// ========================================
void ShopManager::ShopLoop()
{
    bool playing = true;

    while (playing)
    {
        // Show the report after the last action's receipt has been seen.
        if (mCurrentTime >= DAY_END)
        {
            playing = HandleEndOfDay();
            continue;
        }

        bool atCounter = mCurrentStation == Station::Counter;
        bool atGarden = mCurrentStation == Station::Garden;
        bool atBrewing = mCurrentStation == Station::Brewing;
        bool atStorage = mCurrentStation == Station::Storage;

        Menu menu;
        menu.AddOption(1, "[=] Counter", mCurrentStation != Station::Counter);
        menu.AddOption(2, "[+] Garden", !atGarden);
        menu.AddOption(3, "[~] Brewing", mCurrentStation != Station::Brewing);
        menu.AddOption(4, "[#] Storage", !atStorage);
        menu.AddOption(17, "[?] Forecast (Today/Tomorrow)");
        menu.AddOption(5, "[..] Wait (up to 10 minutes)", mCurrentTime < DAY_END);
        menu.AddOption(18, "[^] Shop Upgrades");
        menu.AddOption(16, "[$] Seed Supplier (5 min per purchase)",
            CanAdvanceTime(SeedSupplier::PURCHASE_TIME));

        if (atCounter)
        {
            menu.AddOption(15, "[>] Serve Customer (5 min)",
                HasFulfillableOrder());
        }
        else if (atGarden)
        {
            bool canPlant = CanAdvanceTime(PLANT_TIME) &&
                mGarden.GetAvailablePlotCount() > 0 &&
                mInventory.GetTotalSeeds() > 0;

            bool canHarvest = CanAdvanceTime(HARVEST_TIME) &&
                mGarden.GetMaturePlotCount(mGameData) > 0;

            menu.AddOption(6, "[+] Plant Seed (5 min)", canPlant);
            menu.AddOption(7, "[v] Harvest Crop (5 min)", canHarvest);
        }
        else if (atBrewing)
        {
            BrewingState state = mBrewing.GetState();
            menu.AddOption(8, "[?] Select Recipe", state == BrewingState::Idle);
            menu.AddOption(9, "[+] Add Ingredient (5 min)", state == BrewingState::Preparing && CanAdvanceTime(5) && mInventory.GetTotalIngredients() > 0);
            const Potion* target = mGameData.GetPotion(mBrewing.GetPotionId());
            bool automatic = target && mUpgrades.GetTimingScore(target->GetRarity()) >= 0;
            menu.AddOption(12, automatic ? "[~] Stir Potion [AUTO]" : "[~] Stir Potion",
                target && mBrewing.CanStir(*target));
            menu.AddOption(13, automatic ? "[o] Bottle Potion (5 min) [AUTO]" :
                "[o] Bottle Potion (5 min)", target && mBrewing.CanBottle(*target) && CanAdvanceTime(5));
            menu.AddOption(11, "[x] Discard Brew", state != BrewingState::Idle);
        }
        else if (atStorage)
        {
            menu.AddOption(6, "[i] Inspect Ingredient",
                mInventory.GetTotalSeeds() > 0 || mInventory.GetTotalIngredients() > 0);
            menu.AddOption(14, "[#] View Finished Potions", mInventory.GetTotalPotions() > 0);
        }

        menu.AddOption(19, "[S] Save Game");
        menu.AddOption(0, "[<] Return to Main Menu");

        int choice = RunMenu(menu, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);

                mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                    mCurrentTime, mCurrentStation != Station::Counter,
                    mRecentDepartureReputation);

                const Potion* target = mGameData.GetPotion(mBrewing.GetPotionId());
                if (target && mBrewing.CanStir(*target))
                    mRenderer.ShowMessage("[!] " + target->GetName() + " needs stirring!");
                if (target && mBrewing.CanBottle(*target) && mBrewing.GetElapsedMinutes() >= target->GetBrewingTime())
                    mRenderer.ShowMessage("[!] " + target->GetName() + " ready to bottle!");
            }, 0, [this](int)
                {
                    RenderCurrentStation();
                }, true);

            switch (choice)
            {
            case 1: ChangeStation(Station::Counter); break;
            case 2: ChangeStation(Station::Garden); break;
            case 3: ChangeStation(Station::Brewing); break;
            case 4: ChangeStation(Station::Storage); break;
            case 5: Wait(); break;
            case 6:
                if (atGarden) { PlantSeed(); }
                else if (atStorage) { InspectIngredient(); }
                break;
            case 7:
                if (atGarden) { HarvestCrop(); }
                break;
            case 8: if (atBrewing) SelectRecipe(); break;
            case 9: if (atBrewing) AddBrewingIngredient(); break;
            case 11: if (atBrewing) DiscardBrew(); break;
            case 12: if (atBrewing) StirBrew(); break;
            case 13: if (atBrewing) BottleBrew(); break;
            case 14: if (mCurrentStation == Station::Storage) InspectPotions(); break;
            case 15: if (atCounter) ServeCustomer(); break;
            case 16: PurchaseSeeds(); break;
            case 17: ViewDemandForecast(); break;
            case 18: ViewShopUpgrades(); break;
            case 19: SaveGame(); break;
            case 0:
                if (ConfirmReturnToMenu()) { playing = false; }
                break;
            }
    }
}

// ========================================
// DAILY PROGRESSION
// ========================================
bool ShopManager::ConfirmReturnToMenu()
{
    Menu confirmation;
    confirmation.AddOption(0, "[<] Keep Playing");
    confirmation.AddOption(1, "[S] Save & Return to Main Menu");
    confirmation.AddOption(2, "[x] Return Without Saving");

    int choice = RunMenu(confirmation, [this]()
        {
            mRenderer.ShowExitConfirmation();
        }, 0);

    if (choice == 1) { return SaveGame(); }
    return choice == 2;
}

bool ShopManager::HandleEndOfDay()
{
    // The final AdvanceTime call already closed all remaining orders.
    mDailyReport.CloseDay(mGold, mReputation.GetReputation(),
        mReputation.GetShopLevel());

    Menu menu;
    menu.AddOption(1, "[>] Start Day " + std::to_string(mDay + 1));
    menu.AddOption(2, "[?] View Tomorrow's Forecast");
    menu.AddOption(3, "[S] Save Game");
    menu.AddOption(0, "[<] Return to Main Menu");

    while (true)
    {
        int choice = RunMenu(menu, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            }, 0, [this](int)
                {
                    mRenderer.ShowDailyReport(mDailyReport.GetSummary());
                }, true, false);

            if (choice == 1)
            {
                StartNextDay();
                return true;
            }

            if (choice == 2)
            {
                ViewDemandForecast(true);
                continue;
            }

            if (choice == 3) { SaveGame(); continue; }

            if (ConfirmReturnToMenu()) { return false; }
    }
}

void ShopManager::StartNextDay()
{
    // From 5 PM today to 7 AM tomorrow (14 hours).
    const int overnightMinutes = (24 * 60 - DAY_END) + DAY_START;

    // Plants keep growing; brewing pauses while the shop is closed.
    // Do not call AdvanceTime: customers should not arrive overnight.
    mGarden.UpdateGrowth(overnightMinutes, mGameData, 0);

    ++mDay;
    mCurrentTime = DAY_START;
    mCurrentStation = Station::Counter;

    // Keep gold, reputation, inventory, plots and brew state.
    // Only the daily orders, notifications and report are reset.
    mOrders.BeginDay();
    mOrders.PrepareForecasts(mDay, mGameData.GetPotions());
    mRecentOrderUpdate = OrderUpdateResult{};
    mRecentDepartureReputation = 0;

    mDailyReport.BeginDay(mDay, mGold, mReputation.GetReputation(),
        mReputation.GetShopLevel());
}

// ========================================
// DEMAND FORECAST
// ========================================
void ShopManager::ViewDemandForecast(bool tomorrow)
{
    while (true)
    {
        Menu menu;
        menu.AddOption(1, tomorrow ? "[?] View Today's Forecast" :
            "[?] View Tomorrow's Forecast");
        menu.AddOption(0, "[<] Back");

        int choice = RunMenu(menu, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            }, 0, [this, tomorrow](int)
                {
                    const DemandForecast& forecast = tomorrow ?
                        mOrders.GetTomorrowForecast() : mOrders.GetTodayForecast();

                    mRenderer.ShowDemandForecast(forecast, mGameData, mInventory,
                        mReputation.GetShopLevel(), tomorrow);
                }, true, false);

            if (choice != 1) { return; }
            tomorrow = !tomorrow;
    }
}

// ========================================
// CHECK IF A CUSTOMER CAN BE SERVED
// ========================================
bool ShopManager::HasFulfillableOrder() const
{
    if (mCurrentTime < SHOP_OPEN || !CanAdvanceTime(SERVE_TIME))
    {
        return false;
    }

    for (const Customer& customer : mOrders.GetCustomers())
    {
        if (mOrders.CanFulfillOrder(customer.GetId(), mCurrentTime, mInventory))
        {
            return true;
        }
    }

    return false;
}

// ========================================
// SERVE CUSTOMER
// ========================================
void ShopManager::ServeCustomer()
{
    if (!HasFulfillableOrder())
    {
        mRenderer.ShowMessage("No orders can currently be fulfilled.");
        InputManager::WaitForEnter();
        return;
    }

    // Select an order. Customers without matching stock are unavailable.
    Menu customers;
    for (const Customer& customer : mOrders.GetCustomers())
    {
        if (!customer.IsWaiting()) { continue; }

        const Potion* potion = mGameData.GetPotion(customer.GetPotionId());
        if (potion == nullptr) { continue; }

        customers.AddOption(customer.GetId(),
            customer.GetName() + " - " + potion->GetName(),
            mOrders.CanFulfillOrder(customer.GetId(), mCurrentTime, mInventory));
    }
    customers.AddOption(0, "Back to Counter");

    int customerId = RunMenu(customers, [this]()
        {
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowMessage("SELECT CUSTOMER");
        }, 0, [this](int id)
            {
                const Customer* customer = mOrders.GetCustomer(id);
                if (customer != nullptr)
                {
                    mRenderer.ShowOrderDetails(*customer, mGameData, mInventory, mCurrentTime);
                }
            }, true);

        if (customerId == 0) { return; }

        const Customer* customer = mOrders.GetCustomer(customerId);
        if (customer == nullptr ||
            !mOrders.CanFulfillOrder(customerId, mCurrentTime, mInventory))
        {
            return;
        }

        const int requestedPotionId = customer->GetPotionId();

        // Only bottles matching the requested potion appear in this menu.
        Menu bottles;
        for (const PotionInstance& bottle : mInventory.GetPotions())
        {
            if (bottle.potionId != requestedPotionId) { continue; }

            bottles.AddOption(bottle.instanceId,
                "Bottle #" + std::to_string(bottle.instanceId) +
                " | Quality: " + std::to_string(bottle.quality) + "%");
        }
        bottles.AddOption(0, "Cancel Sale");

        int bottleId = RunMenu(bottles, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                mRenderer.ShowMessage("SELECT BOTTLE (Enter to sell)");
            }, 0, [this, customerId](int id)
                {
                    const Customer* selected = mOrders.GetCustomer(customerId);
                    if (selected != nullptr)
                    {
                        mRenderer.ShowOrderDetails(*selected, mGameData, mInventory, mCurrentTime);
                    }

                    const PotionInstance* bottle = mInventory.GetPotionInstance(id);
                    if (bottle != nullptr)
                    {
                        mRenderer.ShowMessage("Selected bottle #" + std::to_string(bottle->instanceId) +
                            " | Quality: " + std::to_string(bottle->quality) + "%");

                        const Potion* potion = mGameData.GetPotion(bottle->potionId);
                        if (selected != nullptr && potion != nullptr)
                        {
                            SaleRewards preview = ReputationManager::CalculateSaleRewards(
                                potion->GetBasePrice(), bottle->quality,
                                selected->GetRemainingPatience(mCurrentTime), selected->GetPatience());

                            mRenderer.ShowSaleRewards(preview);
                        }
                    }
                }, true);

            if (bottleId == 0) { return; }

            // Preview the exact payout before committing the sale.
            const Potion* potion = mGameData.GetPotion(requestedPotionId);
            const PotionInstance* bottle = mInventory.GetPotionInstance(bottleId);
            customer = mOrders.GetCustomer(customerId);

            if (!CanAdvanceTime(SERVE_TIME) || potion == nullptr ||
                bottle == nullptr || customer == nullptr ||
                bottle->potionId != requestedPotionId ||
                !mOrders.CanFulfillOrder(customerId, mCurrentTime, mInventory))
            {
                mRenderer.ShowMessage("Unable to complete the sale.");
                InputManager::WaitForEnter();
                return;
            }

            const SaleRewards preview = ReputationManager::CalculateSaleRewards(
                potion->GetBasePrice(), bottle->quality,
                customer->GetRemainingPatience(mCurrentTime), customer->GetPatience());

            if (!preview.valid ||
                preview.totalGold > static_cast<long long>((std::numeric_limits<int>::max)()) - mGold)
            {
                mRenderer.ShowMessage("Unable to accept payment for the sale.");
                InputManager::WaitForEnter();
                return;
            }

            OrderSaleResult sale;
            if (!mOrders.FulfillOrder(customerId, bottleId, mCurrentTime,
                mGameData, mInventory, sale))
            {
                mRenderer.ShowMessage("That order can no longer be fulfilled.");
                InputManager::WaitForEnter();
                return;
            }

            // Use the receipt snapshot, never the removed bottle or served customer.
            SaleRewards rewards = ReputationManager::CalculateSaleRewards(
                sale.goldEarned, sale.quality, sale.remainingPatience, sale.totalPatience);

            int oldLevel = mReputation.GetShopLevel();
            mGold += static_cast<int>(rewards.totalGold);
            int actualReputation = mReputation.ApplyReputation(rewards.reputationChange);
            mDailyReport.RecordSale(sale, rewards);

            // The unlocked level is available to the next arrival.
            AdvanceTime(SERVE_TIME);

            mRenderer.ClearScreen();
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowSaleResult(sale, rewards, actualReputation,
                mOrders, mGameData, SERVE_TIME);

            if (mReputation.GetShopLevel() > oldLevel)
            {
                mRenderer.ShowLevelUp(oldLevel, mReputation.GetShopLevel());
            }

            mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                mCurrentTime, true, mRecentDepartureReputation);
            InputManager::WaitForEnter();
}

// ========================================
// SHOP UPGRADES
// ========================================
void ShopManager::ViewShopUpgrades()
{
    while (mCurrentTime < DAY_END)
    {
        Menu menu;
        int level = mReputation.GetShopLevel();

        for (const UpgradeDefinition& upgrade : UpgradeManager::GetDefinitions())
        {
            std::string label = upgrade.name;
            if (mUpgrades.IsOwned(upgrade.id))
            {
                label += mUpgrades.IsEnabled(upgrade.id) ?
                    " [AUTO]" : " [MANUAL]";
            }
            else
            {
                label += " - " + std::to_string(upgrade.price) + " G";
                if (level < upgrade.requiredLevel)
                    label += " [Level " + std::to_string(upgrade.requiredLevel) + "]";
                else if (mGold < upgrade.price)
                    label += " [Need gold]";
                else if (!CanAdvanceTime(UpgradeManager::PURCHASE_TIME))
                    label += " [Shop closing]";
            }

            // Keep every row inspectable, including locked upgrades.
            menu.AddOption(static_cast<int>(upgrade.id), label);
        }
        menu.AddOption(0, "[<] Return to Station");

        int choice = RunMenu(menu, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                    mCurrentTime, true, mRecentDepartureReputation);
            }, 0, [this](int selected)
                {
                    mRenderer.ShowUpgradeDetails(
                        UpgradeManager::GetDefinition(static_cast<UpgradeId>(selected)),
                        mUpgrades, mReputation.GetShopLevel(), mGold,
                        CanAdvanceTime(UpgradeManager::PURCHASE_TIME));
                }, true, false);

            if (choice == 0) { return; }

            UpgradeId id = static_cast<UpgradeId>(choice);
            const UpgradeDefinition* upgrade = UpgradeManager::GetDefinition(id);
            if (upgrade == nullptr) { continue; }

            if (mUpgrades.IsOwned(id))
            {
                // Owned upgrades can be toggled without gold or time cost.
                mUpgrades.SetEnabled(id, !mUpgrades.IsEnabled(id));
                continue;
            }

            if (!CanAdvanceTime(UpgradeManager::PURCHASE_TIME) ||
                !mUpgrades.CanPurchase(id, mReputation.GetShopLevel(), mGold))
            {
                mRenderer.ShowMessage("This upgrade is currently unavailable.");
                InputManager::WaitForEnter();
                continue;
            }

            Menu confirm;
            confirm.AddOption(0, "Cancel Purchase");
            confirm.AddOption(1, "Buy for " + std::to_string(upgrade->price) + " G");
            int buy = RunMenu(confirm, [this]()
                {
                    mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                }, 0, [this, upgrade](int)
                    {
                        mRenderer.ShowUpgradeDetails(upgrade, mUpgrades,
                            mReputation.GetShopLevel(), mGold,
                            CanAdvanceTime(UpgradeManager::PURCHASE_TIME));
                    }, true, false);

                if (buy != 1) { continue; }

                UpgradePurchaseResult result;
                if (!CanAdvanceTime(UpgradeManager::PURCHASE_TIME) ||
                    !mUpgrades.Purchase(id, mReputation.GetShopLevel(), mGold, result))
                {
                    mRenderer.ShowMessage("Purchase failed. No gold was spent.");
                    InputManager::WaitForEnter();
                    continue;
                }

                mDailyReport.RecordUpgradePurchase(result);
                AdvanceTime(UpgradeManager::PURCHASE_TIME);

                mRenderer.ClearScreen();
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                mRenderer.ShowUpgradeReceipt(*upgrade, result);
                mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                    mCurrentTime, true, mRecentDepartureReputation);
                InputManager::WaitForEnter();
    }
}

// ========================================
// SEED SUPPLIER
// ========================================
void ShopManager::PurchaseSeeds()
{
    if (!CanAdvanceTime(SeedSupplier::PURCHASE_TIME))
    {
        return;
    }

    while (CanAdvanceTime(SeedSupplier::PURCHASE_TIME))
    {
        Menu seeds;
        int shopLevel = mReputation.GetShopLevel();

        for (const Ingredient& ingredient : mGameData.GetIngredients())
        {
            int requiredLevel = SeedSupplier::GetRequiredLevel(ingredient.GetRarity());
            int maximum = SeedSupplier::GetMaxPurchasable(
                ingredient, mInventory, shopLevel, mGold);
            std::string label = ingredient.GetName() + " - " +
                std::to_string(ingredient.GetSeedCost()) + " G";

            if (requiredLevel < 1)
            {
                label += " [Unavailable]";
            }
            else if (shopLevel < requiredLevel)
            {
                label += " [Level " + std::to_string(requiredLevel) + "]";
            }
            else if (maximum == 0)
            {
                label += " [Cannot buy]";
            }

            seeds.AddOption(ingredient.GetId(), label, maximum > 0);
        }

        seeds.AddOption(0, "[<] Return to Station");

        int ingredientId = RunMenu(seeds, [this]()
            {
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                mRenderer.ShowMessage("SEED SUPPLIER - SELECT SEED");
                mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                    mCurrentTime, true, mRecentDepartureReputation);
            }, 0, [this](int id)
                {
                    const Ingredient* ingredient = mGameData.GetIngredient(id);
                    if (ingredient != nullptr)
                    {
                        mRenderer.ShowSupplierDetails(*ingredient, mInventory,
                            mReputation.GetShopLevel(), mGold);
                    }
                    else
                    {
                        mRenderer.ShowSupplierInfo();
                    }
                }, true);

            if (ingredientId == 0) { return; }

            const Ingredient* ingredient = mGameData.GetIngredient(ingredientId);
            if (ingredient == nullptr) { continue; }

            int maximum = SeedSupplier::GetMaxPurchasable(
                *ingredient, mInventory, mReputation.GetShopLevel(), mGold);
            if (maximum <= 0) { continue; }

            // Show all affordable batch sizes, with the total before confirmation.
            Menu quantities;
            for (int quantity = 1; quantity <= maximum; ++quantity)
            {
                quantities.AddOption(quantity,
                    std::to_string(quantity) + " seed(s) - " +
                    std::to_string(ingredient->GetSeedCost() * quantity) + " G");
            }
            quantities.AddOption(0, "Back to Seed Supplier");

            int quantity = RunMenu(quantities, [this]()
                {
                    mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                    mRenderer.ShowMessage("SELECT QUANTITY (Enter to purchase)");
                }, 0, [this, ingredient](int selected)
                    {
                        mRenderer.ShowSupplierDetails(*ingredient, mInventory,
                            mReputation.GetShopLevel(), mGold);

                        if (selected > 0)
                        {
                            mRenderer.ShowSeedPurchasePreview(*ingredient, selected, mGold);
                        }
                    }, true);

                if (quantity == 0) { continue; }

                // Recheck time and the entire transaction before modifying inventory.
                if (!CanAdvanceTime(SeedSupplier::PURCHASE_TIME)) { return; }

                SeedPurchaseResult result;
                if (!SeedSupplier::PurchaseSeeds(ingredientId, quantity, mGameData,
                    mInventory, mReputation.GetShopLevel(), mGold, result))
                {
                    mRenderer.ShowMessage("Purchase failed. No gold was spent.");
                    InputManager::WaitForEnter();
                    continue;
                }

                mDailyReport.RecordPurchase(result);
                AdvanceTime(SeedSupplier::PURCHASE_TIME);

                mRenderer.ClearScreen();
                mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
                mRenderer.ShowSeedPurchaseResult(*ingredient, result, mInventory);
                mRenderer.ShowOrderNotifications(mOrders, mRecentOrderUpdate,
                    mCurrentTime, true, mRecentDepartureReputation);
                InputManager::WaitForEnter();
    }
}

// ========================================
// RENDER CURRENT STATION
// ========================================
void ShopManager::RenderCurrentStation()
{
    switch (mCurrentStation)
    {
    case Station::Counter:
        mRenderer.ShowCounter(mCurrentTime, SHOP_OPEN, SHOP_CLOSE, DAY_END,
            mReputation.GetShopLevel(), mOrders, mGameData, mInventory);
        break;
    case Station::Garden: mRenderer.ShowGarden(mGarden, mGameData); break;
    case Station::Brewing: mRenderer.ShowBrewing(mBrewing, mGameData); break;
    case Station::Storage: mRenderer.ShowStorage(mGameData, mInventory); break;
    }
}

// ========================================
// CHANGE STATION
// ========================================
void ShopManager::ChangeStation(Station station)
{
    mCurrentStation = station;
}

// ========================================
// TIME MANAGEMENT
// ========================================
bool ShopManager::CanAdvanceTime(int minutes) const
{
    return minutes > 0 && minutes <= DAY_END - mCurrentTime;
}

void ShopManager::AdvanceTime(int minutes, int excludedPlotId)
{
    if (!CanAdvanceTime(minutes)) { return; }
    mCurrentTime += minutes;
    mGarden.UpdateGrowth(minutes, mGameData, excludedPlotId);
    mBrewing.Update(minutes);

    mRecentOrderUpdate = mOrders.UpdateOrders(
        mCurrentTime, SHOP_OPEN, SHOP_CLOSE, DAY_END,
        mReputation.GetShopLevel(), mGameData.GetPotions());

    mDailyReport.RecordOrderUpdate(mRecentOrderUpdate);

    // Apply once, when time advances; rendering only displays the result.
    mRecentDepartureReputation = mReputation.ApplyDeparturePenalties(
        mRecentOrderUpdate.expiredCustomerIds.size() +
        mRecentOrderUpdate.endOfDayCustomerIds.size());
}

void ShopManager::Wait()
{
    if (mCurrentTime >= DAY_END)
    {
        mRenderer.ShowMessage("The day has already ended!");
        InputManager::WaitForEnter();
        return;
    }
    int minutesToWait = std::min(WAIT_TIME, DAY_END - mCurrentTime);
    int previousMatureCount = mGarden.GetMaturePlotCount(mGameData);
    AdvanceTime(minutesToWait);
    mRenderer.ShowMessage(std::to_string(minutesToWait) + " minutes have passed.");
    int newlyMature = mGarden.GetMaturePlotCount(mGameData) - previousMatureCount;
    if (newlyMature > 0)
    {
        mRenderer.ShowMessage(std::to_string(newlyMature) + " crop(s) are now ready to harvest!");
    }
    if (mCurrentTime >= DAY_END)
    {
        mRenderer.ShowMessage("The workday has ended.");
        mRenderer.ShowMessage("Press Enter to view your daily report.");
    }
    InputManager::WaitForEnter();
}

// ========================================
// INSPECT INGREDIENT
// ========================================
void ShopManager::InspectIngredient()
{
    int ingredientId = SelectIngredient(false);
    if (ingredientId == 0) { return; }
    const Ingredient* ingredient = mGameData.GetIngredient(ingredientId);
    if (ingredient == nullptr) { return; }
    mRenderer.ClearScreen();
    mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
    mRenderer.ShowIngredientDetails(*ingredient, mInventory);
    InputManager::WaitForEnter();
}

// ========================================
// SELECT INGREDIENT
// ========================================
int ShopManager::SelectIngredient(bool planting, int plotId)
{
    Menu menu;
    for (const Ingredient& ingredient : mGameData.GetIngredients())
    {
        int id = ingredient.GetId();
        int seeds = mInventory.GetSeedQuantity(id);
        if (!planting && seeds == 0 && mInventory.GetIngredientQuantity(id) == 0)
            continue;
        std::string label = ingredient.GetName();
        if (planting)
        {
            label += " (" + std::to_string(seeds) + " seeds)";
        }
        menu.AddOption(id, label, !planting || seeds > 0);
    }
    return RunMenu(menu, [this, planting, plotId]()
        {
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowMessage(planting
                ? "SELECT SEED - PLOT " + std::to_string(plotId)
                : "INSPECT INGREDIENT");
        }, 0, [this](int id)
            {
                const Ingredient* ingredient = mGameData.GetIngredient(id);
                if (ingredient != nullptr)
                {
                    mRenderer.ShowIngredientDetails(*ingredient, mInventory);
                }
            }, true);
}

// ========================================
// PLANT SEED
// ========================================
void ShopManager::PlantSeed()
{
    if (!CanAdvanceTime(PLANT_TIME))
    {
        mRenderer.ShowMessage("There is not enough time left to plant!");
        InputManager::WaitForEnter(); return;
    }
    if (mGarden.GetAvailablePlotCount() == 0)
    {
        mRenderer.ShowMessage("All garden plots are occupied!");
        InputManager::WaitForEnter(); return;
    }
    if (mInventory.GetTotalSeeds() == 0)
    {
        mRenderer.ShowMessage("You do not have any seeds to plant!");
        InputManager::WaitForEnter(); return;
    }
    int plotId = SelectGardenPlot(false);
    if (plotId == 0) { return; }
    const GardenPlot* plot = mGarden.GetPlot(plotId);
    if (plot == nullptr || !plot->IsEmpty())
    {
        mRenderer.ShowMessage("That plot is already occupied!");
        InputManager::WaitForEnter(); return;
    }
    int ingredientId = SelectIngredient(true, plotId);
    if (ingredientId == 0) { return; }
    const Ingredient* ingredient = mGameData.GetIngredient(ingredientId);
    if (ingredient == nullptr)
    {
        mRenderer.ShowMessage("Invalid ingredient selected.");
        InputManager::WaitForEnter(); return;
    }
    if (!mInventory.HasSeeds(ingredientId, 1))
    {
        mRenderer.ShowMessage("You do not own any of those seeds!");
        InputManager::WaitForEnter(); return;
    }
    if (mGarden.PlantSeed(plotId, ingredientId, mGameData, mInventory))
    {
        int previousMatureCount = mGarden.GetMaturePlotCount(mGameData);
        AdvanceTime(PLANT_TIME, plotId);
        mRenderer.ShowMessage(ingredient->GetName() + " successfully planted in Plot " + std::to_string(plotId) + "!");
        mRenderer.ShowMessage(std::to_string(PLANT_TIME) + " minutes have passed.");
        int newlyMature = mGarden.GetMaturePlotCount(mGameData) - previousMatureCount;
        if (newlyMature > 0)
        {
            mRenderer.ShowMessage(std::to_string(newlyMature) + " crop(s) are now ready to harvest!");
        }
    }
    else { mRenderer.ShowMessage("Unable to plant the selected seed."); }
    InputManager::WaitForEnter();
}

// ========================================
// HARVEST CROP
// ========================================
void ShopManager::HarvestCrop()
{
    if (!CanAdvanceTime(HARVEST_TIME))
    {
        mRenderer.ShowMessage("There is not enough time left to harvest!");
        InputManager::WaitForEnter(); return;
    }
    if (mGarden.GetMaturePlotCount(mGameData) == 0)
    {
        mRenderer.ShowMessage("There are no crops ready to harvest!");
        InputManager::WaitForEnter(); return;
    }
    int plotId = SelectGardenPlot(true);
    if (plotId == 0) { return; }
    const GardenPlot* plot = mGarden.GetPlot(plotId);
    if (plot == nullptr || plot->IsEmpty())
    {
        mRenderer.ShowMessage("There is nothing planted in that plot!");
        InputManager::WaitForEnter(); return;
    }
    const Ingredient* ingredient = mGameData.GetIngredient(plot->GetIngredientId());
    if (ingredient == nullptr)
    {
        mRenderer.ShowMessage("Invalid ingredient definition.");
        InputManager::WaitForEnter(); return;
    }
    if (!plot->IsMature(ingredient->GetGrowthTime()))
    {
        int remainingGrowth = ingredient->GetGrowthTime() - plot->GetGrowthProgress();
        mRenderer.ShowMessage(ingredient->GetName() + " is not ready to harvest!");
        mRenderer.ShowMessage(std::to_string(remainingGrowth) + " minutes of growth remaining.");
        InputManager::WaitForEnter(); return;
    }
    if (mGarden.HarvestCrop(plotId, mGameData, mInventory))
    {
        int previousMatureCount = mGarden.GetMaturePlotCount(mGameData);
        AdvanceTime(HARVEST_TIME);
        mRenderer.ShowMessage("Successfully harvested " + std::to_string(ingredient->GetHarvestYield()) + " " + ingredient->GetName() + "!");
        mRenderer.ShowMessage("Ingredients added to Storage.");
        mRenderer.ShowMessage("Plot " + std::to_string(plotId) + " is now available.");
        mRenderer.ShowMessage(std::to_string(HARVEST_TIME) + " minutes have passed.");
        int newlyMature = mGarden.GetMaturePlotCount(mGameData) - previousMatureCount;
        if (newlyMature > 0)
        {
            mRenderer.ShowMessage(std::to_string(newlyMature) + " additional crop(s) are now ready to harvest!");
        }
    }
    else { mRenderer.ShowMessage("Unable to harvest the selected crop."); }
    InputManager::WaitForEnter();
}

// ========================================
// SELECT GARDEN PLOT
// ========================================
int ShopManager::SelectGardenPlot(bool harvesting)
{
    GridMenu menu(2);
    for (const GardenPlot& plot : mGarden.GetPlots())
    {
        bool eligible = plot.IsEmpty();
        if (harvesting)
        {
            const Ingredient* ingredient = mGameData.GetIngredient(plot.GetIngredientId());
            eligible = ingredient != nullptr && plot.IsMature(ingredient->GetGrowthTime());
        }
        menu.AddOption(plot.GetPlotId(), eligible);
    }
    if (!menu.HasEnabledOption()) { return 0; }
    bool needsRedraw = true;
    while (true)
    {
        if (needsRedraw)
        {
            mRenderer.ClearScreen();
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowMessage(harvesting ? "SELECT A MATURE CROP" : "SELECT AN EMPTY PLOT");
            mRenderer.ShowGarden(mGarden, mGameData, &menu);
            std::cout << "  Arrow keys / WASD: Move | Enter: Select | Escape: Cancel\n";
            std::cout << std::flush;
            needsRedraw = false;
        }
        InputAction action = InputManager::GetInputAction();
        if (action == InputAction::Cancel) { return 0; }
        int previousIndex = menu.GetSelectedIndex();
        if (menu.HandleInput(action)) { return menu.GetSelectedId(); }
        needsRedraw = previousIndex != menu.GetSelectedIndex();
    }
}

// ========================================
// BREWING ACTIONS
// ========================================
void ShopManager::SelectRecipe()
{
    Menu menu;
    for (const Potion& potion : mGameData.GetPotions())
    {
        std::string name = potion.GetName();
        if (OrderManager::GetRarityWeight(potion.GetRarity(),
            mReputation.GetShopLevel()) > 0)
        {
            if (mOrders.GetTodayForecast().IsFeatured(potion.GetId()))
                name += " [Today]";
            if (mOrders.GetTomorrowForecast().IsFeatured(potion.GetId()))
                name += " [Tomorrow]";
        }
        menu.AddOption(potion.GetId(), name);
    }
    int id = RunMenu(menu, [this]()
        {
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowMessage("SELECT RECIPE");
        }, 0, [this](int selected)
            {
                const Potion* potion = mGameData.GetPotion(selected);
                if (potion) mRenderer.ShowRecipe(*potion, mGameData, mInventory);
            }, true);
        if (id != 0) mBrewing.SelectRecipe(id, mGameData);
}

void ShopManager::AddBrewingIngredient()
{
    if (!CanAdvanceTime(5) || mBrewing.GetState() != BrewingState::Preparing) return;
    Menu menu;
    for (const Ingredient& ingredient : mGameData.GetIngredients())
    {
        int id = ingredient.GetId();
        int quantity = mInventory.GetIngredientQuantity(id);
        std::string label = ingredient.GetName() + " (" + std::to_string(quantity) + ")";
        if (mUpgrades.GetPreparationScore(ingredient.GetRarity()) >= 0)
            label += " [AUTO]";
        menu.AddOption(id, label, quantity > 0);
    }
    int id = RunMenu(menu, [this]()
        {
            mRenderer.ShowShopHeader(mDay, mCurrentTime, mReputation, mGold);
            mRenderer.ShowMessage("ADD ONE INGREDIENT - 5 MINUTES");
        }, 0, [this](int)
            {
                mRenderer.ShowBrewing(mBrewing, mGameData);
            }, true);
        const Ingredient* ingredient = mGameData.GetIngredient(id);
        if (!ingredient || !mInventory.HasIngredients(id, 1)) return;
        int length = 3;
        switch (ingredient->GetRarity())
        {
        case Rarity::Uncommon: length = 5; break;
        case Rarity::Rare: length = 7; break;
        default: break;
        }
        mRenderer.ClearScreen();
        mRenderer.ShowMessage("PREPARING " + ingredient->GetName());
        int score = mUpgrades.GetPreparationScore(ingredient->GetRarity());
        bool automated = score != UpgradeManager::MANUAL_SCORE;
        if (!automated)
            score = QuickTimeEvent::RunDirectionalQTE(length, 5.0f);

        if (mBrewing.AddIngredient(id, mInventory, score))
        {
            AdvanceTime(5);
            mRenderer.ShowMessage(std::string(automated ?
                "Automatic preparation score: " : "Preparation score: ") +
                std::to_string(score) + "%");

            // Preparation takes five minutes; the brewing timer starts AFTER it.
            const Potion* recipe = mGameData.GetPotion(mBrewing.GetPotionId());
            if (recipe != nullptr && mBrewing.StartWhenReady(*recipe))
            {
                mRenderer.ShowMessage(ConsoleStyle::Paint(
                    "Brew started! Return at the halfway mark to stir.",
                    ConsoleStyle::Green()));
                if (!mBrewing.MatchesRecipe(*recipe))
                    mRenderer.ShowMessage(ConsoleStyle::Paint(
                        "Recipe mismatch: final quality will be reduced.",
                        ConsoleStyle::Gold()));
            }
            InputManager::WaitForEnter();
        }
}

void ShopManager::DiscardBrew()
{
    if (mBrewing.GetState() == BrewingState::Idle) return;
    Menu menu;
    menu.AddOption(0, "Keep brew");
    menu.AddOption(1, "Discard contents");
    int choice = RunMenu(menu, [this]()
        {
            mRenderer.ShowMessage("Discard the brew? Ingredients will not be refunded.");
        }, 0);
    if (choice == 1) mBrewing.Reset();
}

void ShopManager::StirBrew()
{
    const Potion* potion = mGameData.GetPotion(mBrewing.GetPotionId());
    if (!potion || !mBrewing.CanStir(*potion)) return;
    int score = ResolveTimingScore(*potion);
    if (mBrewing.RecordHalfwayStir(*potion, score))
    {
        bool automated = mUpgrades.GetTimingScore(potion->GetRarity()) >= 0;
        mRenderer.ShowMessage(std::string(automated ? "Automatic stirring score: " :
            "Stirring score: ") + std::to_string(mBrewing.GetHalfwayScore()) +
            "% (after lateness cap)");
        InputManager::WaitForEnter();
    }
}

int ShopManager::ResolveTimingScore(const Potion& potion)
{
    int automatedScore = mUpgrades.GetTimingScore(potion.GetRarity());
    if (automatedScore != UpgradeManager::MANUAL_SCORE)
    {
        mRenderer.ClearScreen();
        return automatedScore;
    }

    int width = 40;
    float speed = 40.0f;
    switch (potion.GetRarity())
    {
    case PotionRarity::Uncommon: width = 30; speed = 55; break;
    case PotionRarity::Rare: width = 20; speed = 75; break;
    case PotionRarity::Legendary: width = 12; speed = 95; break;
    default: break;
    }
    mRenderer.ClearScreen();
    return QuickTimeEvent::RunTimingQTE(width, speed);
}

void ShopManager::BottleBrew()
{
    const Potion* potion = mGameData.GetPotion(mBrewing.GetPotionId());
    if (!potion || !mBrewing.CanBottle(*potion) || !CanAdvanceTime(5)) return;
    if (mBrewing.GetElapsedMinutes() < potion->GetBrewingTime() || mBrewing.GetHalfwayScore() < 0 || !mBrewing.MatchesRecipe(*potion))
    {
        Menu menu;
        menu.AddOption(0, "Keep Brewing");
        menu.AddOption(1, "Bottle Anyway");
        if (RunMenu(menu, [this]() { mRenderer.ShowMessage("Incomplete brew: quality will suffer."); }, 0) != 1) return;
    }
    int score = ResolveTimingScore(*potion);
    BrewingResult result{};
    int id = mBrewing.Bottle(*potion, mInventory, score, result);
    if (id == 0)
    {
        mRenderer.ShowMessage("Unable to store potion. Brew retained.");
        InputManager::WaitForEnter();
        return;
    }
    AdvanceTime(5);
    mRenderer.ClearScreen();
    mRenderer.ShowBrewResult(*potion, result, id);
    if (mUpgrades.GetTimingScore(potion->GetRarity()) >= 0)
        mRenderer.ShowMessage("Final stirring QTE automated.");
    InputManager::WaitForEnter();
}

void ShopManager::InspectPotions()
{
    Menu menu;
    for (const PotionInstance& item : mInventory.GetPotions())
    {
        const Potion* potion = mGameData.GetPotion(item.potionId);
        if (potion) menu.AddOption(item.instanceId, potion->GetName() + " #" + std::to_string(item.instanceId));
    }
    menu.AddOption(0, "Return to Storage");
    RunMenu(menu, [this]() { mRenderer.ShowMessage("FINISHED POTIONS"); }, 0,
        [this](int id) {
            const PotionInstance* item = mInventory.GetPotionInstance(id);
            if (!item) { mRenderer.ShowMessage("Total bottles: " + std::to_string(mInventory.GetTotalPotions())); return; }
            const Potion* potion = mGameData.GetPotion(item->potionId);
            if (potion) mRenderer.ShowMessage(potion->GetName() + " | Quality: " + std::to_string(item->quality) + "%");
        }, true);
}
