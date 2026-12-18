#include "SaveManager.h"

#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdio>
#include <limits>
#include <utility>
#include <set>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace
{
    constexpr const char* MAGIC = "BREW_BLOOM_V1";
    constexpr int DAY_START = 420;
    constexpr int SHOP_OPEN = 480;
    constexpr int SHOP_CLOSE = 960;
    constexpr int DAY_END = 1020;
    constexpr int MAX_ITEMS = 100000;

    bool Fail(std::string& error, const std::string& message)
    {
        error = message;
        return false;
    }

    bool ReadTag(std::istream& in, const std::string& expected)
    {
        std::string tag;
        return (in >> tag) && tag == expected;
    }

    bool ReadCount(std::istream& in, int& count, int maximum)
    {
        return (in >> count) && count >= 0 && count <= maximum;
    }

    bool ValidScore(int value) { return value >= 0 && value <= 100; }
    bool ValidLevel(int value) { return value >= 1 && value <= ReputationManager::MAX_LEVEL; }
    bool ValidBool(int value) { return value == 0 || value == 1; }

    struct PlotRecord
    {
        int id;
        int ingredientId;
        int progress;
    };

    // Rebuild the garden using its normal public methods, with a separate
    // temporary seed inventory. No seed is deducted from the loaded inventory.
    bool RestoreGarden(Garden& garden, int count, std::vector<PlotRecord> plots,
        const GameData& data)
    {
        garden.Initialize(count);
        if (garden.GetPlotCount() != count) { return false; }
        Inventory temporary;
        temporary.Initialize(data);

        // Plant the oldest crops first and advance only the garden clock.
        std::sort(plots.begin(), plots.end(), [](const PlotRecord& a, const PlotRecord& b)
            {
                return a.progress > b.progress;
            });
        int previous = plots.empty() ? 0 : plots.front().progress;
        for (const PlotRecord& plot : plots)
        {
            if (plot.ingredientId == 0) { continue; }
            int delta = previous - plot.progress;
            if (delta > 0) { garden.UpdateGrowth(delta, data, 0); }
            if (!temporary.AddSeeds(plot.ingredientId, 1) ||
                !garden.PlantSeed(plot.id, plot.ingredientId, data, temporary))
                return false;
            previous = plot.progress;
        }
        if (previous > 0) { garden.UpdateGrowth(previous, data, 0); }

        for (const PlotRecord& record : plots)
        {
            const GardenPlot* plot = garden.GetPlot(record.id);
            if (plot == nullptr) { return false; }
            if (record.ingredientId == 0)
            {
                if (!plot->IsEmpty()) { return false; }
            }
            else if (plot->IsEmpty() ||
                plot->GetIngredientId() != record.ingredientId ||
                plot->GetGrowthProgress() != record.progress)
                return false;
        }
        return true;
    }
}

// ========================================
// SAVE FILE AVAILABILITY
// ========================================
bool SaveManager::HasSave(const std::string& filename)
{
    std::ifstream in(filename, std::ios::binary);
    return in.good();
}

// ========================================
// WRITE A VERSIONED TEXT SAVE
// ========================================
bool SaveManager::Save(const SavedGame& game, const GameData& data,
    const std::string& filename, std::string& error)
{
    if (filename.empty()) { return Fail(error, "Invalid save filename."); }
    const std::string temporary = filename + ".tmp";
    std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
    if (!out) { return Fail(error, "Cannot open save file for writing."); }

    out << MAGIC << '\n';
    out << "SHOP " << game.day << ' ' << game.currentTime << ' '
        << game.gold << ' ' << game.station << '\n';
    out << "REPUTATION " << game.reputation.mReputation << ' '
        << game.reputation.mShopLevel << '\n';

    out << "INVENTORY " << game.inventory.mItems.size() << '\n';
    for (const InventoryItem& item : game.inventory.mItems)
        out << item.ingredientId << ' ' << item.seedQuantity << ' '
        << item.ingredientQuantity << '\n';
    out << "BOTTLES " << game.inventory.mNextPotionInstanceId << ' '
        << game.inventory.mPotions.size() << '\n';
    for (const PotionInstance& bottle : game.inventory.mPotions)
        out << bottle.instanceId << ' ' << bottle.potionId << ' '
        << bottle.quality << '\n';

    out << "GARDEN " << game.garden.GetPlotCount() << '\n';
    for (const GardenPlot& plot : game.garden.GetPlots())
        out << plot.GetPlotId() << ' '
        << (plot.IsEmpty() ? 0 : plot.GetIngredientId()) << ' '
        << (plot.IsEmpty() ? 0 : plot.GetGrowthProgress()) << '\n';

    const BrewingStation& brew = game.brewing;
    out << "BREW " << static_cast<int>(brew.mState) << ' '
        << brew.mPotionId << ' ' << brew.mElapsedMinutes << ' '
        << brew.mHalfwayScore << ' ' << brew.mContents.size() << ' '
        << brew.mPreparationScores.size() << '\n';
    for (const RecipeIngredient& item : brew.mContents)
        out << item.ingredientId << ' ' << item.quantity << '\n';
    for (int score : brew.mPreparationScores) { out << score << ' '; }
    out << '\n';

    out << "ORDERS " << game.orders.mNextCustomerId << ' '
        << game.orders.mNextArrivalTime << ' '
        << game.orders.mCustomers.size() << '\n';
    for (const Customer& customer : game.orders.mCustomers)
        out << customer.GetId() << ' ' << std::quoted(customer.GetName()) << ' '
        << customer.GetPotionId() << ' ' << customer.GetArrivalTime() << ' '
        << customer.GetPatience() << ' '
        << static_cast<int>(customer.GetStatus()) << '\n';

    // Store the random generator's state, so loading cannot reroll a day.
    out << "RANDOM " << game.orders.mRandom << '\n';
    for (const DemandForecast* forecast :
        { &game.orders.mTodayForecast, &game.orders.mTomorrowForecast })
    {
        out << "FORECAST " << forecast->mDay << ' '
            << forecast->mFeaturedPotionIds.size();
        for (int id : forecast->mFeaturedPotionIds) { out << ' ' << id; }
        out << '\n';
    }

    out << "UPGRADES " << game.upgrades.mOwnedUpgrades.size() << '\n';
    for (const OwnedUpgrade& upgrade : game.upgrades.mOwnedUpgrades)
        out << static_cast<int>(upgrade.id) << ' ' << upgrade.enabled << '\n';

    const DaySummary& s = game.report.mSummary;
    out << "REPORT " << game.report.mClosed << ' ' << s.day << ' '
        << s.openingGold << ' ' << s.closingGold << ' '
        << s.openingReputation << ' ' << s.closingReputation << ' '
        << s.openingLevel << ' ' << s.closingLevel << ' '
        << s.salesGold << ' ' << s.tipsGold << ' '
        << s.seedExpenses << ' ' << s.seedsPurchased << ' '
        << s.upgradeExpenses << ' ' << s.upgradesPurchased << ' '
        << s.customersArrived << ' ' << s.customersServed << ' '
        << s.customersExpired << ' ' << s.customersLeftAtClosing << ' '
        << s.totalPotionQuality << '\n';
    out << "END\n";
    out.flush();
    out.close();
    if (!out)
    {
        std::remove(temporary.c_str());
        return Fail(error, "Failed while writing save file.");
    }

    // Validate the completed temporary file before replacing an older save.
    SavedGame verified;
    if (!Load(temporary, data, verified, error))
    {
        std::remove(temporary.c_str());
        return false;
    }

#ifdef _WIN32
    if (!MoveFileExA(temporary.c_str(), filename.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
#else
    if (std::rename(temporary.c_str(), filename.c_str()) != 0)
#endif
    {
        std::remove(temporary.c_str());
        return Fail(error, "Unable to replace the existing save file.");
    }

    error.clear();
    return true;
}

// ========================================
// READ INTO A TEMPORARY GAME
// ========================================
bool SaveManager::Load(const std::string& filename, const GameData& data,
    SavedGame& game, std::string& error)
{
    std::ifstream in(filename, std::ios::binary);
    if (!in) { return Fail(error, "Save file not found."); }
    // Bound the size of a file before parsing variable-length lists.
    in.seekg(0, std::ios::end);
    if (in.tellg() < 0 || in.tellg() > 16000000)
        return Fail(error, "Save file is too large or unreadable.");
    in.seekg(0, std::ios::beg);

    SavedGame candidate;
    if (!ReadTag(in, MAGIC)) { return Fail(error, "Unknown or damaged save format."); }

    if (!ReadTag(in, "SHOP") ||
        !(in >> candidate.day >> candidate.currentTime >> candidate.gold >> candidate.station) ||
        candidate.day < 1 || candidate.day > 1000000 || candidate.gold < 0 ||
        candidate.currentTime < DAY_START || candidate.currentTime > DAY_END ||
        candidate.currentTime % 5 != 0 || candidate.station < 0 || candidate.station > 3)
        return Fail(error, "Invalid shop data.");

    if (!ReadTag(in, "REPUTATION") ||
        !(in >> candidate.reputation.mReputation >> candidate.reputation.mShopLevel) ||
        candidate.reputation.mReputation < 0 || !ValidLevel(candidate.reputation.mShopLevel) ||
        (candidate.reputation.mShopLevel < ReputationManager::MAX_LEVEL &&
            candidate.reputation.mReputation >= ReputationManager::GetLevelThreshold(
                candidate.reputation.mShopLevel + 1)))
        return Fail(error, "Invalid reputation data.");

    int count = 0;
    candidate.inventory.Initialize(data);
    if (!ReadTag(in, "INVENTORY") ||
        !ReadCount(in, count, data.GetIngredientCount()) ||
        count != data.GetIngredientCount())
        return Fail(error, "Invalid inventory count.");

    std::set<int> ids;
    for (int i = 0; i < count; ++i)
    {
        InventoryItem item{};
        if (!(in >> item.ingredientId >> item.seedQuantity >> item.ingredientQuantity) ||
            data.GetIngredient(item.ingredientId) == nullptr ||
            !ids.insert(item.ingredientId).second ||
            item.seedQuantity < 0 || item.ingredientQuantity < 0)
            return Fail(error, "Invalid ingredient inventory.");
        if ((item.seedQuantity > 0 && !candidate.inventory.AddSeeds(item.ingredientId, item.seedQuantity)) ||
            (item.ingredientQuantity > 0 && !candidate.inventory.AddIngredients(item.ingredientId, item.ingredientQuantity)))
            return Fail(error, "Unable to restore ingredient stock.");
    }

    if (!ReadTag(in, "BOTTLES") || !(in >> candidate.inventory.mNextPotionInstanceId) ||
        candidate.inventory.mNextPotionInstanceId < 1 || !ReadCount(in, count, MAX_ITEMS))
        return Fail(error, "Invalid bottle count.");
    ids.clear();
    for (int i = 0; i < count; ++i)
    {
        PotionInstance item{};
        if (!(in >> item.instanceId >> item.potionId >> item.quality) ||
            item.instanceId < 1 || item.instanceId >= candidate.inventory.mNextPotionInstanceId ||
            !ids.insert(item.instanceId).second || !ValidScore(item.quality) ||
            data.GetPotion(item.potionId) == nullptr)
            return Fail(error, "Invalid saved potion.");
        candidate.inventory.mPotions.push_back(item);
    }

    if (!ReadTag(in, "GARDEN") || !ReadCount(in, count, 64) || count < 1)
        return Fail(error, "Invalid garden size.");
    std::vector<PlotRecord> plots;
    ids.clear();
    for (int i = 0; i < count; ++i)
    {
        PlotRecord plot{};
        if (!(in >> plot.id >> plot.ingredientId >> plot.progress) ||
            plot.id < 1 || plot.id > count || !ids.insert(plot.id).second ||
            plot.progress < 0 ||
            (plot.ingredientId == 0 ? plot.progress != 0 :
                data.GetIngredient(plot.ingredientId) == nullptr))
            return Fail(error, "Invalid garden plot.");
        plots.push_back(plot);
    }
    if (!RestoreGarden(candidate.garden, count, plots, data))
        return Fail(error, "Unable to restore garden progress.");

    BrewingStation& brew = candidate.brewing;
    int state, scoreCount;
    if (!ReadTag(in, "BREW") ||
        !(in >> state >> brew.mPotionId >> brew.mElapsedMinutes >> brew.mHalfwayScore) ||
        state < 0 || state > 2 || brew.mElapsedMinutes < 0 ||
        brew.mHalfwayScore < -1 || brew.mHalfwayScore > 100 ||
        !ReadCount(in, count, data.GetIngredientCount()) ||
        !ReadCount(in, scoreCount, MAX_ITEMS))
        return Fail(error, "Invalid cauldron data.");
    brew.mState = static_cast<BrewingState>(state);
    ids.clear();
    long long ingredientCount = 0;
    for (int i = 0; i < count; ++i)
    {
        RecipeIngredient item{};
        if (!(in >> item.ingredientId >> item.quantity) ||
            item.quantity <= 0 || data.GetIngredient(item.ingredientId) == nullptr ||
            !ids.insert(item.ingredientId).second)
            return Fail(error, "Invalid cauldron ingredients.");
        ingredientCount += item.quantity;
        brew.mContents.push_back(item);
    }
    if (ingredientCount != scoreCount)
        return Fail(error, "Cauldron ingredient and score counts disagree.");
    for (int i = 0; i < scoreCount; ++i)
    {
        int score;
        if (!(in >> score) || !ValidScore(score))
            return Fail(error, "Invalid preparation score.");
        brew.mPreparationScores.push_back(score);
    }

    const Potion* recipe = data.GetPotion(brew.mPotionId);
    if ((state == 0 && (brew.mPotionId != 0 || count != 0 ||
        brew.mElapsedMinutes != 0 || brew.mHalfwayScore != -1)) ||
        (state != 0 && recipe == nullptr) ||
        (state == 1 && (brew.mElapsedMinutes != 0 || brew.mHalfwayScore != -1)) ||
        (state == 2 && count == 0) ||
        (state == 2 && brew.mHalfwayScore >= 0 &&
            brew.mElapsedMinutes < BrewingStation::GetHalfwayMinute(*recipe)))
        return Fail(error, "Inconsistent brewing state.");

    OrderManager& orders = candidate.orders;
    if (!ReadTag(in, "ORDERS") ||
        !(in >> orders.mNextCustomerId >> orders.mNextArrivalTime) ||
        orders.mNextCustomerId < 1 ||
        (candidate.currentTime < SHOP_OPEN ? orders.mNextArrivalTime != -1 :
            (orders.mNextArrivalTime < SHOP_OPEN || orders.mNextArrivalTime > DAY_END ||
                (orders.mNextArrivalTime < SHOP_CLOSE &&
                    orders.mNextArrivalTime <= candidate.currentTime))) ||
        !ReadCount(in, count, 100))
        return Fail(error, "Invalid order schedule.");

    ids.clear();
    int served = 0, departed = 0, waiting = 0;
    for (int i = 0; i < count; ++i)
    {
        int id, potionId, arrival, patience, status;
        std::string name;
        if (!(in >> id >> std::quoted(name) >> potionId >> arrival >> patience >> status) ||
            id < 1 || id >= orders.mNextCustomerId || !ids.insert(id).second ||
            name.empty() || name.size() > 64 || name.find_first_of("\r\n") != std::string::npos ||
            data.GetPotion(potionId) == nullptr || arrival < SHOP_OPEN ||
            arrival >= SHOP_CLOSE || arrival > candidate.currentTime || patience < 1 ||
            patience > 105 || status < 0 || status > 2)
            return Fail(error, "Invalid customer record.");

        Customer customer(id, name, potionId, arrival, patience);
        if (status == static_cast<int>(OrderStatus::Served))
        {
            customer.MarkServed(arrival);
            ++served;
        }
        else if (status == static_cast<int>(OrderStatus::Departed))
        {
            customer.MarkDeparted();
            ++departed;
        }
        else
        {
            if (candidate.currentTime == DAY_END ||
                customer.GetRemainingPatience(candidate.currentTime) == 0)
                return Fail(error, "Expired customer is still waiting.");
            ++waiting;
        }
        orders.mCustomers.push_back(customer);
    }
    if (waiting > OrderManager::GetCapacity(candidate.reputation.mShopLevel))
        return Fail(error, "Too many waiting customers.");

    if (!ReadTag(in, "RANDOM") || !(in >> orders.mRandom))
        return Fail(error, "Invalid random generator state.");

    int forecastDay = candidate.day;
    for (DemandForecast* forecast : { &orders.mTodayForecast, &orders.mTomorrowForecast })
    {
        if (!ReadTag(in, "FORECAST") || !(in >> forecast->mDay) ||
            forecast->mDay != forecastDay || !ReadCount(in, count, 4))
            return Fail(error, "Invalid forecast date.");
        std::set<PotionRarity> tiers;
        for (int i = 0; i < count; ++i)
        {
            int id;
            if (!(in >> id)) { return Fail(error, "Missing featured recipe."); }
            const Potion* potion = data.GetPotion(id);
            if (!potion || !tiers.insert(potion->GetRarity()).second)
                return Fail(error, "Invalid featured recipe.");
            forecast->mFeaturedPotionIds.push_back(id);
        }
        // Every rarity with multiple recipes must have exactly one featured recipe.
        for (PotionRarity rarity : {PotionRarity::Common, PotionRarity::Uncommon,
            PotionRarity::Rare, PotionRarity::Legendary})
        {
            int recipes = 0;
            for (const Potion& potion : data.GetPotions())
                if (potion.GetRarity() == rarity && potion.GetId() > 0) { ++recipes; }
            if ((recipes >= 2) != (tiers.count(rarity) == 1))
                return Fail(error, "Incomplete forecast tiers.");
        }
        ++forecastDay;
    }

    if (!ReadTag(in, "UPGRADES") ||
        !ReadCount(in, count, static_cast<int>(UpgradeManager::GetDefinitions().size())))
        return Fail(error, "Invalid upgrade count.");
    ids.clear();
    for (int i = 0; i < count; ++i)
    {
        int id, enabled;
        if (!(in >> id >> enabled) || !ValidBool(enabled) || !ids.insert(id).second)
            return Fail(error, "Invalid upgrade state.");
        const UpgradeDefinition* def = UpgradeManager::GetDefinition(static_cast<UpgradeId>(id));
        if (!def || def->requiredLevel > candidate.reputation.mShopLevel)
            return Fail(error, "Invalid owned upgrade.");
        candidate.upgrades.mOwnedUpgrades.push_back({ def->id, enabled == 1 });
    }

    DaySummary& s = candidate.report.mSummary;
    int closed;
    if (!ReadTag(in, "REPORT") ||
        !(in >> closed >> s.day >> s.openingGold >> s.closingGold
            >> s.openingReputation >> s.closingReputation >> s.openingLevel >> s.closingLevel
            >> s.salesGold >> s.tipsGold >> s.seedExpenses >> s.seedsPurchased
            >> s.upgradeExpenses >> s.upgradesPurchased >> s.customersArrived
            >> s.customersServed >> s.customersExpired >> s.customersLeftAtClosing
            >> s.totalPotionQuality) ||
        !ValidBool(closed) || closed != (candidate.currentTime == DAY_END) ||
        s.day != candidate.day || s.openingGold < 0 || s.closingGold < 0 ||
        s.openingReputation < 0 || s.closingReputation < 0 ||
        !ValidLevel(s.openingLevel) || !ValidLevel(s.closingLevel) ||
        s.openingLevel > candidate.reputation.mShopLevel ||
        s.salesGold < 0 || s.salesGold > 100000000000LL ||
        s.tipsGold < 0 || s.tipsGold > 100000000000LL ||
        s.seedExpenses < 0 || s.seedExpenses > 100000000000LL ||
        s.upgradeExpenses < 0 || s.upgradeExpenses > 100000000000LL ||
        s.seedsPurchased < 0 || s.upgradesPurchased < 0 ||
        s.upgradesPurchased > static_cast<int>(candidate.upgrades.GetOwnedUpgrades().size()) ||
        s.customersArrived != static_cast<int>(orders.mCustomers.size()) ||
        s.customersServed != served || s.customersExpired < 0 ||
        s.customersLeftAtClosing < 0 ||
        static_cast<long long>(s.customersExpired) + s.customersLeftAtClosing != departed ||
        (!closed && s.customersLeftAtClosing != 0) ||
        s.totalPotionQuality < 0 || s.totalPotionQuality > served * 100 ||
        s.openingGold + s.salesGold + s.tipsGold - s.seedExpenses -
        s.upgradeExpenses != candidate.gold ||
        (closed && (s.closingGold != candidate.gold ||
            s.closingReputation != candidate.reputation.mReputation ||
            s.closingLevel != candidate.reputation.mShopLevel)))
        return Fail(error, "Invalid daily report.");
    candidate.report.mClosed = closed == 1;

    if (!ReadTag(in, "END")) { return Fail(error, "Save file is incomplete."); }
    in >> std::ws;
    if (in.peek() != std::char_traits<char>::eof())
        return Fail(error, "Unexpected trailing save data.");

    // Commit only after every section has been validated.
    game = std::move(candidate);
    error.clear();
    return true;
}
