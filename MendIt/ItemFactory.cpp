#include "ItemFactory.h"

std::vector<Item*> TreforestItemFactory::GetItems()
{
    std::vector<Item*> items;
    Utils::ReadItemsFromFile("treforest.items", items);
    return items;
}

std::vector<Item*> PontypriddItemFactory::GetItems()
{
    std::vector<Item*> items;
    Utils::ReadItemsFromFile("pontypridd.items", items);
    return items;
}

std::vector<Item*> CardiffItemFactory::GetItems()
{
    std::vector<Item*> items;
    Utils::ReadItemsFromFile("cardiff.items", items);
    return items;
}
