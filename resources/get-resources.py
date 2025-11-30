from pathlib import Path
import requests
import lxml.html as html
from typing import Optional, Any
from dataclasses import dataclass
import json
import time

DEFAULT_URL_WIKI = "https://satisfactory.wiki.gg"
DEFAULT_URL_ASSEMBLY_PARTS = DEFAULT_URL_WIKI + "/wiki/Category:Project_Assembly_parts"
DEFAULT_URL_CRAFTING_COMPONENTS = DEFAULT_URL_WIKI + "/wiki/Category:Crafting_components"

KEY_URL = "$url"
KEY_CLASS = "class"
KEY_ID = "id"
TAG_DIV = "div"


def getWebpage(url: str) -> Optional[str]:
    response = requests.get(url)
    if (not response.ok):
        return None
    return response.text;

def hasAttributes(element: html.HtmlElement, attributes: dict[str, Any]) -> bool:
    for key, value in attributes.items():
        if (key not in element.attrib or
            element.attrib[key] != value):
            return False
    return True

def get(parent: html.HtmlElement, tag: str, attributes: dict[str, Any] = {}) -> Optional[html.HtmlElement]:
    child: html.HtmlElement
    for child in parent.getchildren():
        if (child.tag == tag and
            hasAttributes(child, attributes)):
            return child
    return None

def getEntries(webpage: str) -> dict[str, str]:
    parsedPage: html.HtmlElement = html.document_fromstring(webpage)

    element: html.HtmlElement = parsedPage.body
    element = get(element, TAG_DIV, {KEY_CLASS: "content-wrapper"})
    element = get(element, TAG_DIV, {KEY_ID: "content"})
    element = get(element, TAG_DIV, {KEY_CLASS: "content-body"})
    element = get(element, "main")
    element = get(element, TAG_DIV, {KEY_ID: "bodyContent"})
    element = get(element, TAG_DIV, {KEY_ID: "mw-content-text"})
    element = get(element, TAG_DIV, {KEY_CLASS: "mw-category-generated"})
    element = get(element, TAG_DIV, {KEY_ID: "mw-pages"})
    element = get(element, TAG_DIV, {KEY_CLASS: "mw-content-ltr"})
    element = get(element, TAG_DIV, {KEY_CLASS: "mw-category mw-category-columns"})

    parts: dict[str, str] = dict();
    group: html.HtmlElement
    for group in element.getchildren():
        groupelement = get(group, "ul")

        entry: html.HtmlElement
        for entry in groupelement.getchildren():
            entry = get(entry, "a")
            parts.update({entry.attrib["title"]: DEFAULT_URL_WIKI + entry.attrib["href"]})
    return parts

@dataclass
class Recipe:
    output: float
    input: dict[str, float]

    def toJson(self) -> dict:
        return {"output": self.output, "input": self.input}

def getRecipes(webpage: str) -> dict[str, Recipe]:
    parsedPage: html.HtmlElement = html.document_fromstring(webpage)

    element: html.HtmlElement = parsedPage.body
    element = get(element, TAG_DIV, {KEY_CLASS: "content-wrapper"})
    element = get(element, TAG_DIV, {KEY_ID: "content"})
    element = get(element, TAG_DIV, {KEY_CLASS: "content-body"})
    element = get(element, "main")
    element = get(element, TAG_DIV, {KEY_ID: "bodyContent"})
    element = get(element, TAG_DIV, {KEY_ID: "mw-content-text"})
    element = get(element, TAG_DIV, {KEY_CLASS: "mw-content-ltr mw-parser-output"})
    element = get(element, "table", {KEY_CLASS: "wikitable sortable recipetable"})
    # technically "jquery-tablesorter" is missing above, but for some reason lxml omits it
    element = get(element, "tbody")

    recipes: dict[str, Recipe] = {}
    tableRow: html.HtmlElement
    for tableRow in element[1:]: # first row is table header
        recipe = Recipe(0.0, {});
        productName, ingredients, _, product, _ = tableRow.getchildren()

        ingredients = get(ingredients, "div", {"class": "recipe-items"})
        for ingredient in ingredients.getchildren():
            amount = float(ingredient.getchildren()[-1].text.split(' ')[0])
            inputName: str = ingredient.getchildren()[-2].text
            recipe.input.update({inputName: amount})

        product = get(product, "div", {"class": "recipe-items"})
        product = get(product, "div", {"class": "recipe-item"})
        productAmount = get(product, "span", {"class": "item-minute"})
        amount = float(productAmount.text.split(' ')[0])
        recipe.output = amount

        outputName: str = productName.text
        recipes[outputName] = recipe

    return recipes;

if __name__ == "__main__":
    outputFile = Path(__file__).parent / "recipes.json"
    tmpOutputFile = outputFile.with_suffix(outputFile.suffix + ".tmp")
    if (not tmpOutputFile.exists()):
        outputFile.unlink(True)
        items: dict[str, dict] = {}

        print("Collecting assembly parts...", end=' ')
        webPage = getWebpage(DEFAULT_URL_ASSEMBLY_PARTS)
        parts = getEntries(webPage)
        items.update({name: {KEY_URL: url} for name, url in parts.items()})
        print("...done.\nCollecting crafting components...", end=' ')
        webPage = getWebpage(DEFAULT_URL_CRAFTING_COMPONENTS)
        parts = getEntries(webPage)
        items.update({name: {KEY_URL: url} for name, url in parts.items()})
        print("...done.")
    else:
        print("Loading existing data...", end=' ')
        with tmpOutputFile.open() as outputStream:
            items: dict[str, dict] = json.load(outputStream)
        print("...done.")

    for item, itemData in list(items.items()):
        if KEY_URL not in itemData:
            continue
        print(f"Loading recipes for {item}...", end=' ')

        webPage = getWebpage(itemData[KEY_URL])
        if (webPage is None):
            print("...stopped. Error 429 encountered, continue later.")
            itemRecipesComplete = False
            break

        try:
            recipes = getRecipes(webPage)
        except AttributeError as error:
            print(f"...skipped due to failure: {error}")
            del items[item]
            continue
        else:
            itemData.update(recipes)
            del itemData[KEY_URL]
            print("...done.")
    else:
        itemRecipesComplete = True

    if (itemRecipesComplete):
        print("Storing final data.")
        tmpOutputFile.unlink()
        storageFile = outputFile
    else:
        print("Storing temporary data.")
        storageFile = tmpOutputFile

    with storageFile.open("w") as outputStream:
        json.dump(parts, outputStream, indent=2)
