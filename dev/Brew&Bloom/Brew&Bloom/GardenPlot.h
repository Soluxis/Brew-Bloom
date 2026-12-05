#pragma once

class GardenPlot
{
private:
    int mPlotId;
    int mIngredientId;
    int mGrowthProgress;

public:
    GardenPlot(int plotId);

    // Getters
    int GetPlotId() const;
    int GetIngredientId() const;
    int GetGrowthProgress() const;

    // Plot status
    bool IsEmpty() const;
    bool IsMature(int growthTime) const;

    // Plot management
    bool Plant(int ingredientId);
    void Grow(int minutes, int growthTime);
    void Reset();
};