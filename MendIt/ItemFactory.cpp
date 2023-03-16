#include "ItemFactory.h"

// Used to get the items for a specific branch
std::vector<Item*> TreforestItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("treforest.items", items);

    // for each item in items set its branch to treforest
    for (int i = 0; i < items.size(); i++)
    {
        items[i]->branchName = "treforest";
    }

    return items;
}

std::vector<Item*> PontypriddItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("pontypridd.items", items);

    // for each item in items set its branch to pontypridd
    for (int i = 0; i < items.size(); i++)
    {
        items[i]->branchName = "pontypridd";
    }

    return items;
}

std::vector<Item*> CardiffItemFactory::GetItems()
{
    std::vector<Item*> items;
    ReadItemsFromFile("cardiff.items", items);

    // for each item in items set its branch to cardiff
    for (int i = 0; i < items.size(); i++)
    {
        items[i]->branchName = "cardiff";
    }

    return items;
}

// Used to read the items for a specific branch from a file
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
        else if (iName == "Hammer")
        {
            items.push_back(new Hammer());
        }
        else if (iName == "Screwdriver")
        {
            items.push_back(new Screwdriver());
        }
        else if (iName == "Saw")
        {
            items.push_back(new Saw());
        }
        else if (iName == "Drill")
        {
            items.push_back(new Drill());
        }
        else if (iName == "Chisel")
        {
            items.push_back(new Chisel());
        }
        else if (iName == "Wrench")
        {
            items.push_back(new Wrench());
        }
        else if (iName == "Pliers")
        {
            items.push_back(new Pliers());
        }
        else if (iName == "Spanner")
        {
            items.push_back(new Spanner());
        }
        else // if the item name is not recognised then print an error
        {
            std::cout << "Error: Unknown item '" << iName << "', found in: " << fileName << std::endl;
        }
    }

    file.close();
}
