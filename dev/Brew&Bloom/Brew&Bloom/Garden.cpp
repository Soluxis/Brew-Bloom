#include "Garden.h"

// ========================================
// INITIALIZE GARDEN
// ========================================

void Garden::Initialize(int plotCount)
{
    mPlots.clear();

    for (int i = 0; i < plotCount; i++)
    {
        mPlots.emplace_back(i + 1);
    }
}


// ========================================
// RESET GARDEN
// ========================================

void Garden::Reset()
{
    for (GardenPlot& plot : mPlots)
    {
        plot.Reset();
    }
}


// ========================================
// FIND PLOT
// ========================================

GardenPlot* Garden::FindPlot(int plotId)
{
    for (GardenPlot& plot : mPlots)
    {
        if (plot.GetPlotId() == plotId)
        {
            return &plot;
        }
    }

    return nullptr;
}


// ========================================
// GET PLOT
// ========================================

const GardenPlot* Garden::GetPlot(int plotId) const
{
    for (const GardenPlot& plot : mPlots)
    {
        if (plot.GetPlotId() == plotId)
        {
            return &plot;
        }
    }

    return nullptr;
}


// ========================================
// PLANT SEED
// ========================================

bool Garden::PlantSeed(
    int plotId,
    int ingredientId,
    const GameData& gameData,
    Inventory& inventory
)
{
    GardenPlot* plot = FindPlot(plotId);

    // Validate plot
    if (plot == nullptr || !plot->IsEmpty())
    {
        return false;
    }

    // Validate ingredient
    if (gameData.GetIngredient(ingredientId) == nullptr)
    {
        return false;
    }

    // Consume one seed
    if (!inventory.RemoveSeeds(ingredientId, 1))
    {
        return false;
    }

    // Plant the ingredient
    if (!plot->Plant(ingredientId))
    {
        // Refund the seed if planting fails
        inventory.AddSeeds(ingredientId, 1);

        return false;
    }

    return true;
}

// ========================================
// HARVEST CROP
// ========================================

bool Garden::HarvestCrop(
    int plotId,
    const GameData& gameData,
    Inventory& inventory
)
{
    GardenPlot* plot = FindPlot(plotId);

    // Validate plot
    if (plot == nullptr || plot->IsEmpty())
    {
        return false;
    }

    // Retrieve ingredient definition
    const Ingredient* ingredient =
        gameData.GetIngredient(
            plot->GetIngredientId()
        );

    if (ingredient == nullptr)
    {
        return false;
    }

    // Check crop maturity
    if (!plot->IsMature(
        ingredient->GetGrowthTime()
    ))
    {
        return false;
    }

    // Add harvested ingredients to inventory
    if (!inventory.AddIngredients(
        ingredient->GetId(),
        ingredient->GetHarvestYield()
    ))
    {
        return false;
    }

    // Clear the harvested plot
    plot->Reset();

    return true;
}


// ========================================
// UPDATE PLANT GROWTH
// ========================================

void Garden::UpdateGrowth(
    int minutes,
    const GameData& gameData,
    int excludedPlotId
)
{
    if (minutes <= 0)
    {
        return;
    }

    for (GardenPlot& plot : mPlots)
    {
        // Skip empty plots
        if (plot.IsEmpty())
        {
            continue;
        }

        // Skip newly planted crop
        if (plot.GetPlotId() == excludedPlotId)
        {
            continue;
        }

        const Ingredient* ingredient =
            gameData.GetIngredient(
                plot.GetIngredientId()
            );

        if (ingredient == nullptr)
        {
            continue;
        }

        plot.Grow(
            minutes,
            ingredient->GetGrowthTime()
        );
    }
}


// ========================================
// GET MATURE PLOT COUNT
// ========================================

int Garden::GetMaturePlotCount(
    const GameData& gameData
) const
{
    int maturePlots = 0;

    for (const GardenPlot& plot : mPlots)
    {
        if (plot.IsEmpty())
        {
            continue;
        }

        const Ingredient* ingredient =
            gameData.GetIngredient(
                plot.GetIngredientId()
            );

        if (ingredient != nullptr &&
            plot.IsMature(ingredient->GetGrowthTime()))
        {
            maturePlots++;
        }
    }

    return maturePlots;
}


// ========================================
// GET ALL PLOTS
// ========================================

const std::vector<GardenPlot>& Garden::GetPlots() const
{
    return mPlots;
}


// ========================================
// GET PLOT COUNT
// ========================================

int Garden::GetPlotCount() const
{
    return static_cast<int>(mPlots.size());
}


// ========================================
// GET AVAILABLE PLOT COUNT
// ========================================

int Garden::GetAvailablePlotCount() const
{
    int availablePlots = 0;

    for (const GardenPlot& plot : mPlots)
    {
        if (plot.IsEmpty())
        {
            availablePlots++;
        }
    }

    return availablePlots;
}