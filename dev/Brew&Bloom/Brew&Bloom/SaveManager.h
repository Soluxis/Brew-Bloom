#pragma once

#include "Inventory.h"
#include "Garden.h"
#include "BrewingStation.h"
#include "OrderManager.h"
#include "ReputationManager.h"
#include "DailyReport.h"
#include "UpgradeManager.h"

#include <string>

// One complete, independent snapshot of the current shop.
struct SavedGame
{
    int day = 1;
    int currentTime = 420;
    int gold = 100;
    int station = 0;

    Inventory inventory;
    Garden garden;
    BrewingStation brewing;
    OrderManager orders;
    ReputationManager reputation;
    DailyReport report;
    UpgradeManager upgrades;
};

class SaveManager
{
public:
    static constexpr const char* DEFAULT_FILENAME = "BrewBloomSave.txt";

    static bool HasSave(const std::string& filename);
    static bool Save(const SavedGame& game, const GameData& data,
        const std::string& filename, std::string& error);
    static bool Load(const std::string& filename, const GameData& data,
        SavedGame& game, std::string& error);
};
