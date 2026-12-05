#pragma once

#include "Ingredient.h"

#include <vector>

class GameData
{
private:
    std::vector<Ingredient> mIngredients;

    void InitializeIngredients();

public:
    GameData();

    const Ingredient* GetIngredient(int id) const;

    const std::vector<Ingredient>& GetIngredients() const;

    int GetIngredientCount() const;
};