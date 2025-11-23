#include "resource.hpp"

#include <cassert>
#include <algorithm>


Resource::Resource(std::string_view name, double extraAmmount):
  mName(name), mRequiredAmmount(extraAmmount), mNrUsingRecipes(0ul)
{
  std::shared_ptr<Calculator> calculator = Calculator::get();
  calculator->add(this);
}

void Resource::operator=(_Recipe &&recipe)
{
  this->setRecipe(1.0, std::move(recipe.mElements));
}

std::ostream &operator<<(std::ostream &stream, const Resource &resource)
{
  stream << resource.mRequiredAmmount << ' ' << resource.mName << "/min";
  return stream;
}

Resource::operator _RecipeElement()
{
  return _RecipeElement(1.0, this);
}

void Resource::setRecipe(double yield, Recipe &&recipe)
{
  assert(mCreationRecipe.empty());

  mYield = yield;
  mCreationRecipe = std::forward<Recipe>(recipe);

  for (const _RecipeElement &element: mCreationRecipe)
  {
    ++(element.mpResource->mNrUsingRecipes);
  }
}

_RecipeElement::_RecipeElement(const _RecipeElement &other)
{
  mFactor = other.mFactor;
  mpResource = other.mpResource;
}

_RecipeElement operator*(double factor, Resource &resource)
{
  return _RecipeElement(factor, &resource);
}

_RecipeElement::operator _Recipe ()
{
  _Recipe recipe;
  recipe.mElements.push_back(_RecipeElement{mFactor, mpResource});

  return recipe;
}

void _RecipeElement::operator=(_RecipeElement &&other)
{
  Resource::Recipe recipe = {_RecipeElement{other.mFactor, other.mpResource}};
  mpResource->setRecipe(mFactor, std::move(recipe));
}

void _RecipeElement::operator=(_Recipe recipe)
{
  mpResource->setRecipe(mFactor, std::move(recipe.mElements));
}

_RecipeElement::_RecipeElement(double factor, Resource *resource):
  mFactor(factor), mpResource(resource)
{}

_Recipe &_Recipe::operator+(_RecipeElement &&element)
{
  mElements.push_back(std::forward<_RecipeElement>(element));
  return *this;
}

_Recipe operator+(_RecipeElement &&lhs, _RecipeElement &&rhs)
{
  _Recipe recipe;
  recipe.mElements.push_back(std::forward<_RecipeElement>(lhs));
  recipe.mElements.push_back(std::forward<_RecipeElement>(rhs));

  return recipe;
}

std::shared_ptr<Calculator> Calculator::get()
{
  if (!msInstance)
    msInstance = std::make_shared<Calculator>();

  return msInstance;
}

void Calculator::calculate()
{
  size_t stageNr = 1;
  while (!mResources.empty())
  {
    Resources stage = this->gatherStage();
    if (stage.empty())
    {
      break;
    }

    std::cout << "Stage " << stageNr++ << ":\n";
    for (Resource *resource: stage)
    {
      this->calculateFor(resource);
      std::cout << *resource << '\n';
    }
    std::cout << '\n';
  }

  if (!mResources.empty())
  {
    Resources::iterator it = mResources.begin();
    std::cout << "\nUnused, defined resources: " << **it;
    for (++it; it != mResources.end(); ++it)
    {
      std::cout << ", " << **it;
    }
    std::cout << '\n';
  }
}

void Calculator::calculateFor(Resource *resource)
{
  double requiredProduction = resource->mRequiredAmmount / resource->mYield;
  for (_RecipeElement &element: resource->mCreationRecipe)
  {
    --(element.mpResource->mNrUsingRecipes);
    element.mpResource->mRequiredAmmount += element.mFactor * requiredProduction;
  }
}

Calculator::Resources Calculator::gatherStage()
{
  Resources stage;
  for (Resources::iterator it = mResources.begin(); it != mResources.end();)
  {
    Resource *resource = *it;
    if (resource->mNrUsingRecipes > 0ul)
    {
      ++it;
      continue;
    }

    if (resource->mRequiredAmmount > 0.0)
    {
      stage.push_back(resource);
    }
    it = mResources.erase(it);
  }

  return stage;
}

void Calculator::add(Resource *resource)
{
  mResources.push_back(resource);
}

std::shared_ptr<Calculator> Calculator::msInstance = nullptr;
