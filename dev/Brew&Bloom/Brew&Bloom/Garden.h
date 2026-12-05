#pragma once

#include "GardenPlot.h"
#include "GameData.h"
#include "Inventory.h"

#include <vector>

class Garden
{
private:
    std::vector<GardenPlot> mPlots;

    GardenPlot* FindPlot(int plotId);

public:
    // Initialization
    void Initialize(int plotCount);
    void Reset();

    // Planting
    bool PlantSeed(
        int plotId,
        int ingredientId,
        const GameData& gameData,
        Inventory& inventory
    );

    // Harvesting
    bool HarvestCrop(
        int plotId,
        const GameData& gameData,
        Inventory& inventory
    );

    // Plant growth
    void UpdateGrowth(
        int minutes,
        const GameData& gameData,
        int excludedPlotId = 0
    );

    int GetMaturePlotCount(
        const GameData& gameData
    ) const;

    // Garden information
    const GardenPlot* GetPlot(int plotId) const;

    const std::vector<GardenPlot>& GetPlots() const;

    int GetPlotCount() const;
    int GetAvailablePlotCount() const;
};