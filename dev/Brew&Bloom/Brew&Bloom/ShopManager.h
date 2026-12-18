#pragma once
#include "ShopRenderer.h"
#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"
#include "Menu.h"
#include "BrewingStation.h"
#include "OrderManager.h"
#include "ReputationManager.h"
#include "SeedSupplier.h"
#include "DailyReport.h"
#include "UpgradeManager.h"
#include "SaveManager.h"
#include <functional>

enum class Station { Counter, Garden, Brewing, Storage };

class ShopManager
{
private:
    ShopRenderer mRenderer;
    GameData mGameData;
    Inventory mInventory;
    Garden mGarden;
    BrewingStation mBrewing;
    OrderManager mOrders;
    OrderUpdateResult mRecentOrderUpdate;
    ReputationManager mReputation;
    DailyReport mDailyReport;
    UpgradeManager mUpgrades;
    int mRecentDepartureReputation = 0;
    static constexpr int DAY_START = 420;
    static constexpr int SHOP_OPEN = 480;
    static constexpr int SHOP_CLOSE = 960;
    static constexpr int DAY_END = 1020;
    static constexpr int PLANT_TIME = 5;
    static constexpr int HARVEST_TIME = 5;
    static constexpr int WAIT_TIME = 10;
    static constexpr int SERVE_TIME = 5;
    int mGold;
    int mDay;
    int mCurrentTime;
    Station mCurrentStation;

    void MainMenu();
    void StartNewGame();
    bool SaveGame();
    void ContinueGame();
    void ShopLoop();
    bool HandleEndOfDay();
    void StartNextDay();
    bool ConfirmReturnToMenu();
    int RunMenu(Menu& menu,
        const std::function<void()>& renderScreen,
        int cancelId = -1,
        const std::function<void(int)>& renderDetails = {},
        bool sideBySide = false, bool showStationNavigation = true);
    void RenderCurrentStation();
    void ChangeStation(Station station);
    bool CanAdvanceTime(int minutes) const;
    void AdvanceTime(int minutes, int excludedPlotId = 0);
    void Wait();

    // ========================================
    // COUNTER ACTIONS
    // ========================================
    bool HasFulfillableOrder() const;
    void ServeCustomer();
    void PurchaseSeeds();
    void ViewShopUpgrades();
    void ViewDemandForecast(bool tomorrow = false);
    void SelectRecipe();
    void AddBrewingIngredient();
    void StirBrew();
    void BottleBrew();
    int ResolveTimingScore(const Potion& potion);
    void InspectPotions();
    void DiscardBrew();
    void InspectIngredient();
    void PlantSeed();
    void HarvestCrop();
    int SelectGardenPlot(bool harvesting);
    int SelectIngredient(bool planting, int plotId = 0);
public:
    ShopManager();
    void Run();
};
