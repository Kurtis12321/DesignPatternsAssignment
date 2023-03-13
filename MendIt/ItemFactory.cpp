#include "ItemFactory.h"

void ItemFactory::ReadItemsFromFile(std::string fileName, std::vector<Item*>& items)
{
    std::fstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "Error: Failed to open file: " << fileName << std::endl;
        return;
    }

    std::string curLine;
    while (std::getline(file, curLine))
    {
        std::stringstream ss(curLine);
        std::string iName;
        double iPrice;
        ss >> iName >> iPrice;
        if (iName == "Brush")
        {
            items.push_back(new Brush());
        }
        else if (iName == "Roller")
        {
            items.push_back(new Roller());
        }
        else if (iName == "Tape")
        {
            items.push_back(new Tape());
        }
        else
        {
            std::cout << "Error: Unknown item '" << iName << "', found in: " << fileName << std::endl;
        }
    }

    file.close();
}

std::vector<Item*> TreforestItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("treforest.items", items);
    return items;
}

std::vector<Item*> PontypriddItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("pontypridd.items", items);
    return items;
}

std::vector<Item*> CardiffItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("cardiff.items", items);
    return items;
}
