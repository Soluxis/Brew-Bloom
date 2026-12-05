#include "GardenPlot.h"

// ========================================
// CONSTRUCTOR
// ========================================

GardenPlot::GardenPlot(int plotId)
    : mPlotId(plotId),
    mIngredientId(0),
    mGrowthProgress(0)
{
}


// ========================================
// GETTERS
// ========================================

int GardenPlot::GetPlotId() const
{
    return mPlotId;
}

int GardenPlot::GetIngredientId() const
{
    return mIngredientId;
}

int GardenPlot::GetGrowthProgress() const
{
    return mGrowthProgress;
}


// ========================================
// CHECK PLOT STATUS
// ========================================

bool GardenPlot::IsEmpty() const
{
    return mIngredientId == 0;
}


// ========================================
// PLANT INGREDIENT
// ========================================

bool GardenPlot::Plant(int ingredientId)
{
    if (!IsEmpty() || ingredientId <= 0)
    {
        return false;
    }

    mIngredientId = ingredientId;
    mGrowthProgress = 0;

    return true;
}


// ========================================
// RESET PLOT
// ========================================

void GardenPlot::Reset()
{
    mIngredientId = 0;
    mGrowthProgress = 0;
}