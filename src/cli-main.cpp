#include "backend.hpp"

#include <iostream>


int main()
{
  Backend backend;
  backend.requestItem("Adaptive Control Unit", 1.0);
  Backend::AlternativeRecipes altRecipes = backend.getAlternativeRecipes();

  std::cout << "Options for alternative recipes:\n";
  for (const auto &[name, recipes]: altRecipes)
  {
    std::cout << '\t' << name << ":\n";
    for (const Backend::RecipeName &recipeName: recipes)
    {
      std::cout << "\t\t" << recipeName << '\n';
    }
  }

  std::vector<Backend::RequiredItems> stages = backend.calculate();
  std::cout << "\nRequired resources:\n";
  std::size_t stageNr = 1ul;
  for (const Backend::RequiredItems &reqItems: stages)
  {
    std::cout << "\tStage " << stageNr++ << ":\n";
    for (const auto &[name, amount]: reqItems)
    {
      std::cout << "\t\t" << name << ": " << amount << "/min\n";
    }
  }
}
