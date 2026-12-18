#include "BrewingStation.h"
#include <limits>
#include <algorithm>
#include <numeric>
#include <cmath>

// ========================================
// RECIPE SELECTION AND INGREDIENTS
// ========================================
bool BrewingStation::SelectRecipe(int potionId, const GameData& gameData)
{
    if (mState != BrewingState::Idle || gameData.GetPotion(potionId) == nullptr)
        return false;
    mPotionId = potionId;
    mState = BrewingState::Preparing;
    return true;
}

bool BrewingStation::AddIngredient(int ingredientId, Inventory& inventory, int score)
{
    if (score < 0 || score > 100 || mState != BrewingState::Preparing || !inventory.HasIngredients(ingredientId, 1))
        return false;
    for (RecipeIngredient& item : mContents)
    {
        if (item.ingredientId == ingredientId)
        {
            if (item.quantity == std::numeric_limits<int>::max()) return false;
            if (!inventory.RemoveIngredients(ingredientId, 1)) return false;
            ++item.quantity;
            mPreparationScores.push_back(score);
            return true;
        }
    }
    mContents.push_back({ ingredientId, 1 });
    if (!inventory.RemoveIngredients(ingredientId, 1))
    {
        mContents.pop_back();
        return false;
    }
    mPreparationScores.push_back(score);
    return true;
}

// ========================================
// BREW STATE
// ========================================
bool BrewingStation::StartBrewing()
{
    if (mState != BrewingState::Preparing || mContents.empty()) return false;
    mState = BrewingState::Brewing;
    return true;
}

long long BrewingStation::GetAddedIngredientCount() const
{
    long long count = 0;
    for (const RecipeIngredient& item : mContents)
        count += item.quantity;
    return count;
}

long long BrewingStation::GetRequiredIngredientCount(const Potion& potion)
{
    long long count = 0;
    for (const RecipeIngredient& item : potion.GetRecipe())
        count += item.quantity;
    return count;
}

bool BrewingStation::StartWhenReady(const Potion& potion)
{
    long long required = GetRequiredIngredientCount(potion);
    if (mState != BrewingState::Preparing || mPotionId != potion.GetId() ||
        required <= 0 || GetAddedIngredientCount() < required)
        return false;

    // Count controls when brewing starts; recipe accuracy still affects quality.
    return StartBrewing();
}

void BrewingStation::Reset()
{
    mState = BrewingState::Idle;
    mPotionId = 0;
    mContents.clear();
    mPreparationScores.clear();
    mElapsedMinutes = 0;
    mHalfwayScore = -1;
}

BrewingState BrewingStation::GetState() const { return mState; }
int BrewingStation::GetPotionId() const { return mPotionId; }
const std::vector<RecipeIngredient>& BrewingStation::GetContents() const { return mContents; }

int BrewingStation::GetIngredientQuantity(int ingredientId) const
{
    for (const RecipeIngredient& item : mContents)
        if (item.ingredientId == ingredientId) return item.quantity;
    return 0;
}

bool BrewingStation::MatchesRecipe(const Potion& potion) const
{
    if (mPotionId != potion.GetId() || mContents.size() != potion.GetRecipe().size()) return false;
    for (const RecipeIngredient& requirement : potion.GetRecipe())
        if (GetIngredientQuantity(requirement.ingredientId) != requirement.quantity) return false;
    return true;
}

// ========================================
// PROGRESSION AND STIRRING
// ========================================
void BrewingStation::Update(int minutes)
{
    if (mState == BrewingState::Brewing && minutes > 0)
        mElapsedMinutes += std::min(minutes, std::numeric_limits<int>::max() - mElapsedMinutes);
}
int BrewingStation::GetElapsedMinutes() const { return mElapsedMinutes; }
int BrewingStation::GetPreparationScore() const
{
    if (mPreparationScores.empty()) return 0;
    return static_cast<int>(std::lround(std::accumulate(mPreparationScores.begin(), mPreparationScores.end(), 0.0) / mPreparationScores.size()));
}
int BrewingStation::GetHalfwayScore() const { return mHalfwayScore; }
int BrewingStation::GetHalfwayMinute(const Potion& potion)
{
    // Round up to a reachable five-minute action boundary.
    return ((potion.GetBrewingTime() + 9) / 10) * 5;
}
bool BrewingStation::CanStir(const Potion& potion) const
{
    return mState == BrewingState::Brewing && mPotionId == potion.GetId() &&
        mHalfwayScore == -1 && mElapsedMinutes >= GetHalfwayMinute(potion);
}
bool BrewingStation::RecordHalfwayStir(const Potion& potion, int score)
{
    if (!CanStir(potion) || score < 0 || score > 100) return false;
    int late = std::max(0, mElapsedMinutes - GetHalfwayMinute(potion) - 5);
    int cap = 100 - std::min(10, late / 5 + (late % 5 != 0)) * 10;
    mHalfwayScore = std::min(score, cap);
    return true;
}

// ========================================
// BOTTLING AND QUALITY
// ========================================
bool BrewingStation::CanBottle(const Potion& potion) const
{
    return mState == BrewingState::Brewing && mPotionId == potion.GetId()
        && mElapsedMinutes > 0;
}

BrewingResult BrewingStation::CalculateQuality(const Potion& potion, int finalScore) const
{
    BrewingResult result{};
    if (!CanBottle(potion)) return result;
    result.preparation = GetPreparationScore();
    result.halfway = std::max(0, mHalfwayScore);
    result.finalStir = std::clamp(finalScore, 0, 100);

    double required = 0, added = 0, matched = 0;
    for (const RecipeIngredient& item : potion.GetRecipe())
    {
        required += item.quantity;
        matched += std::min(item.quantity, GetIngredientQuantity(item.ingredientId));
    }
    for (const RecipeIngredient& item : mContents) added += item.quantity;
    result.recipeAccuracy = static_cast<int>(std::lround(100.0 * matched / std::max(required, added)));

    int ideal = potion.GetBrewingTime();
    double difference = std::abs(static_cast<double>(mElapsedMinutes) - ideal);
    result.durationAccuracy = static_cast<int>(std::lround(100.0 * std::max(0.0, 1.0 - difference / ideal)));
    double base = result.preparation * 0.4 + result.halfway * 0.3 + result.finalStir * 0.3;
    result.quality = static_cast<int>(std::lround(base * result.recipeAccuracy / 100.0 * result.durationAccuracy / 100.0));
    return result;
}

int BrewingStation::Bottle(const Potion& potion, Inventory& inventory, int finalScore, BrewingResult& result)
{
    if (!CanBottle(potion) || finalScore < 0 || finalScore > 100) return 0;
    result = CalculateQuality(potion, finalScore);
    int id = inventory.AddPotion(potion.GetId(), result.quality);
    if (id != 0) Reset();
    return id;
}
