#pragma once
#include "Ingredient.h"
#include "Potion.h"
#include <vector>

class GameData
{
private:
    std::vector<Ingredient> mIngredients;
    std::vector<Potion> mPotions;
    void InitializeIngredients();
    void InitializePotions();
public:
    GameData();
    const Ingredient* GetIngredient(int id) const;
    const std::vector<Ingredient>& GetIngredients() const;
    int GetIngredientCount() const;
    const Potion* GetPotion(int id) const;
    const std::vector<Potion>& GetPotions() const;
    int GetPotionCount() const;
};
