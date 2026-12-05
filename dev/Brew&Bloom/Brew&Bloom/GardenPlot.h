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

    bool IsEmpty() const;

    // Plot management
    bool Plant(int ingredientId);
    void Reset();
};