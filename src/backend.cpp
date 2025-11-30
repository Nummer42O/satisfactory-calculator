#include "backend.hpp"

#include <fstream>
#include <algorithm>
#include <cassert>


static json loadJson()
{
  std::ifstream resourceFile(RESOURCE_PATH);
  return json::parse(resourceFile);
}

Backend::Backend():
  cmRecipes(loadJson()),
  mRecipeSelection({}),
  mRequestedItems({}),
  mCalculationItems({}),
  mItemsNeedInference(true)
{
  mCalculationItems.reserve(cmRecipes.size());
}

void Backend::requestItem(ItemName name, double requiredAmount)
{
  mRequestedItems.insert_or_assign(name, requiredAmount);
  mItemsNeedInference = true;
}

void Backend::setRecipeSelection(ItemName name, RecipeName recipe)
{
  mRecipeSelection.insert_or_assign(name, recipe);
  mItemsNeedInference = true;
}

Backend::AlternativeRecipes Backend::getAlternativeRecipes()
{
  if (mItemsNeedInference)
  {
    this->inferRequiredItems();
  }

  AlternativeRecipes alternativeRecipes;
  for (const Item &item: mCalculationItems)
  {
    std::optional<RecipeNames> recipeNames = this->getAlternativeRecipeNames(item.name);
    if (recipeNames.has_value())
    {
      alternativeRecipes.emplace(item.name, recipeNames.value());
    }
  }
  return alternativeRecipes;
}

std::vector<Backend::RequiredItems> Backend::calculate()
{
  if (mItemsNeedInference)
  {
    this->inferRequiredItems();
  }

  std::vector<RequiredItems> stages;
  while (!mCalculationItems.empty())
  {
    Items selectedItems;
    for (Items::iterator it = mCalculationItems.begin(); it != mCalculationItems.end();)
    {
      if (it->nrRequiring == 0ul)
      {
        selectedItems.push_back(std::move(*it));
        it = mCalculationItems.erase(it);
      }
      else
      {
        ++it;
      }
    }

    RequiredItems requiredItems;
    for (const Item &item: selectedItems)
    {
      this->calculateSubstep(item);
      requiredItems.insert_or_assign(item.name, item.requiredAmount);
    }
    stages.push_back(requiredItems);
  }

  return stages;
}

void Backend::calculateSubstep(const Item &item)
{
  if (!item.recipe.has_value())
  {
    return;
  }

  const Recipe &recipe = item.recipe.value();
  double production = item.requiredAmount / recipe.yield;
  for (Ingredients::const_iterator ingredientsIt = recipe.ingredients.begin(); ingredientsIt != recipe.ingredients.end(); ++ingredientsIt)
  {
    Items::iterator it = std::find_if(
      mCalculationItems.begin(), mCalculationItems.end(),
      [ingredientsIt](const Item &item) -> bool
      {
        return item.name == ingredientsIt->first;
      }
    );
    assert(it != mCalculationItems.end());
    it->requiredAmount += ingredientsIt->second * production;
    --(it->nrRequiring);
  }
}

void Backend::inferRequiredItems()
{
  assert(cmRecipes.is_object());
  mCalculationItems.clear();
  for (const auto &[name, amount]: mRequestedItems)
  {
    const Item &item = mCalculationItems.emplace_back(
      name, 0ul, amount, this->getRecipe(name)
    );
    assert(item.recipe.has_value());
    const Recipe &recipe = item.recipe.value();
    this->addProduction(recipe.ingredients);
  }

  mItemsNeedInference = false;
}

std::optional<Backend::RecipeNames> Backend::getAlternativeRecipeNames(const ItemName &name)
{
  assert(cmRecipes.is_object());
  if (!cmRecipes.contains(name))
  {
    return {};
  }

  const json &itemRecipes = cmRecipes[name];
  if (itemRecipes.size() == 1ul)
  {
    return {};
  }

  RecipeNames alternativeRecipes{};
  alternativeRecipes.reserve(itemRecipes.size());
  for (auto it = itemRecipes.begin(); it != itemRecipes.end(); ++it)
  {
    alternativeRecipes.push_back(it.key());
  }
  return alternativeRecipes;
}

std::optional<Backend::Recipe> Backend::getRecipe(const ItemName &name)
{
  assert(cmRecipes.is_object());
  if (!cmRecipes.contains(name))
  {
    return {};
  }

  const json &itemRecipes = cmRecipes[name];
  const json &recipe = itemRecipes.at(
    mRecipeSelection.contains(name) ? mRecipeSelection[name] : name
  );
  return Recipe{
    .yield = recipe["output"].get<double>(),
    .ingredients = recipe["input"].get<Ingredients>()
  };
}

void Backend::addProduction(const Ingredients &ingredients)
{
  for (const Ingredients::value_type &ingredient: ingredients)
  {
    // check if the item was already handeled
    Items::iterator it = std::find_if(
      mCalculationItems.begin(), mCalculationItems.end(),
      [&ingredient](const Item &item) -> bool
      {
        return item.name == ingredient.first;
      }
    );
    // if so, just increase the usage counter
    if (it != mCalculationItems.end())
    {
      ++(it->nrRequiring);
      continue;
    }

    // otherwise emplace it
    const Item &item = mCalculationItems.emplace_back(
      ingredient.first, 1ul, 0.0, this->getRecipe(ingredient.first)
    );
    assert(item.name != "");
    // check if it has a recipe (ores don't) and recurse deeper
    if (item.recipe.has_value())
    {
      const Recipe &recipe = item.recipe.value();
      this->addProduction(recipe.ingredients);
    }
  }
}
