#pragma once

#include <string_view>
#include <map>
#include <vector>
#include <optional>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

#ifndef RESOURCE_PATH
#error "Missing RESOURCE_PATH macro."
#endif // !defined(RESOURCE_PATH)


class Backend
{
public:
  using ItemName = std::string;
  using RequiredItems = std::map<ItemName, double>; // item: required amount
  using RecipeName = ItemName;
  using RecipeNames = std::vector<RecipeName>;
  using AlternativeRecipes = std::map<ItemName, RecipeNames>;

private:
  using RecipeSelection = std::map<ItemName, RecipeName>; // item: alternative recipe selection
  using Ingredients = std::map<ItemName, double>;
  struct Recipe
  {
    double yield;
    Ingredients ingredients;
  };
  struct Item
  {
    ItemName name;
    std::size_t nrRequiring = 0ul;
    double requiredAmount = 0.0;
    std::optional<Recipe> recipe = {};
  };
  using Items = std::vector<Item>;

public:
  Backend();

  void requestItem(
    ItemName name,
    double requiredAmount
  );
  void setRecipeSelection(
    ItemName name,
    RecipeName recipe
  );
  AlternativeRecipes getAlternativeRecipes();
  std::vector<Backend::RequiredItems> calculate();
private:
  void calculateSubstep(
    const Item &item
  );
  void inferRequiredItems();
  std::optional<RecipeNames> getAlternativeRecipeNames(
    const ItemName &name
  );
  std::optional<Recipe> getRecipe(
    const ItemName &name
  );
  void addProduction(
    const Ingredients &ingredients
  );

private:
  const json cmRecipes;
  RecipeSelection mRecipeSelection;
  RequiredItems mRequestedItems;
  Items mCalculationItems;
  bool mItemsNeedInference;
};
