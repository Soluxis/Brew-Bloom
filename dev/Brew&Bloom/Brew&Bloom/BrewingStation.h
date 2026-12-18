#pragma once
#include "Inventory.h"
#include <vector>

enum class BrewingState { Idle, Preparing, Brewing };

struct BrewingResult
{
    int preparation;
    int halfway;
    int finalStir;
    int recipeAccuracy;
    int durationAccuracy;
    int quality;
};

class BrewingStation
{
private:
    friend class SaveManager;

    BrewingState mState = BrewingState::Idle;
    int mPotionId = 0;
    std::vector<RecipeIngredient> mContents;
    std::vector<int> mPreparationScores;
    int mElapsedMinutes = 0;
    int mHalfwayScore = -1; // -1 means not attempted.

public:
    bool SelectRecipe(int potionId, const GameData& gameData);
    bool AddIngredient(int ingredientId, Inventory& inventory, int score);
    bool StartBrewing();
    bool StartWhenReady(const Potion& potion);
    long long GetAddedIngredientCount() const;
    static long long GetRequiredIngredientCount(const Potion& potion);
    void Reset();
    void Update(int minutes);
    int GetElapsedMinutes() const;
    int GetPreparationScore() const;
    int GetHalfwayScore() const;
    bool CanStir(const Potion& potion) const;
    bool RecordHalfwayStir(const Potion& potion, int score);
    static int GetHalfwayMinute(const Potion& potion);
    BrewingState GetState() const;
    int GetPotionId() const;
    const std::vector<RecipeIngredient>& GetContents() const;
    int GetIngredientQuantity(int ingredientId) const;
    bool CanBottle(const Potion& potion) const;
    BrewingResult CalculateQuality(const Potion& potion, int finalScore) const;
    int Bottle(const Potion& potion, Inventory& inventory, int finalScore, BrewingResult& result);
    bool MatchesRecipe(const Potion& potion) const;
};
