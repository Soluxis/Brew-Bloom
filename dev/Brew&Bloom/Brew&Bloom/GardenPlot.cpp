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

bool GardenPlot::IsMature(int growthTime) const
{
    if (IsEmpty() || growthTime <= 0)
    {
        return false;
    }

    return mGrowthProgress >= growthTime;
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
// ADVANCE PLANT GROWTH
// ========================================

void GardenPlot::Grow(int minutes, int growthTime)
{
    if (IsEmpty() || minutes <= 0 || growthTime <= 0)
    {
        return;
    }

    if (IsMature(growthTime))
    {
        return;
    }

    int remainingGrowth =
        growthTime - mGrowthProgress;

    if (minutes >= remainingGrowth)
    {
        mGrowthProgress = growthTime;
    }
    else
    {
        mGrowthProgress += minutes;
    }
}


// ========================================
// RESET PLOT
// ========================================

void GardenPlot::Reset()
{
    mIngredientId = 0;
    mGrowthProgress = 0;
}