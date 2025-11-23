#pragma once

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <memory>


class _RecipeElement;
class _Recipe;
class Calculator;

class Resource
{
friend class _RecipeElement;
friend class Calculator;

private:
  using Recipe = std::vector<_RecipeElement>;

public:
  Resource(
    std::string_view name,
    double extraAmmount = 0.0
  );

  Resource(const Resource &) = delete;
  Resource &operator=(const Resource &) = delete;
  Resource(Resource &&) = delete;
  Resource &operator=(Resource &&) = delete;

  void operator=(_Recipe &&recipe);

  friend std::ostream &operator<<(
    std::ostream &stream,
    const Resource &resource
  );
  operator _RecipeElement ();

private:
  void setRecipe(
    double yield,
    Recipe &&recipe
  );

private:
  const std::string mName;
  double mYield;
  Recipe mCreationRecipe;
  size_t mNrUsingRecipes;
  double mRequiredAmmount;
};
std::ostream &operator<<(
  std::ostream &stream,
  const Resource &resource
);

class _RecipeElement
{
friend class Resource;
friend class Calculator;

public:
  _RecipeElement(const _RecipeElement &other);

  friend _RecipeElement operator*(
    double factor,
    Resource &resource
  );
  operator _Recipe ();
  void operator=(_RecipeElement &&other);
  void operator=(_Recipe recipe);

private:
  _RecipeElement(
    double factor,
    Resource *resource
  );

private:
  double mFactor;
  Resource *mpResource;
};
_RecipeElement operator*(
  double factor,
  Resource &resource
);

class _Recipe
{
friend class _RecipeElement;
friend class Resource;

public:
  _Recipe &operator+(
    _RecipeElement &&element
  );
  friend _Recipe operator+(
    _RecipeElement &&lhs,
    _RecipeElement &&rhs
  );

private:
  std::vector<_RecipeElement> mElements;
};
_Recipe operator+(
  _RecipeElement &&lhs,
  _RecipeElement &&rhs
);

class Calculator
{
friend class Resource;

private:
  using Resources = std::vector<Resource *>;

public:
  static std::shared_ptr<Calculator> get();
  void calculate();

private:
  void calculateFor(
    Resource *resource
  );
  Resources gatherStage();

  void add(
    Resource *resource
  );

private:
  static std::shared_ptr<Calculator> msInstance;
  Resources mResources;
};
