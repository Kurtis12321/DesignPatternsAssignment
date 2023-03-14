//
// Created by Kurtis Baker on 14/03/2023.
//

#include "Utils.h"

void Utils::ReadItemsFromFile(std::string fileName, std::vector<Item*>& items)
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

// Will read accessories from a file for a given item and add them to the items vector
void Utils::ReadAccessoriesFromFile(std::string fileName, Item item, std::vector<Item*> &items)
{
    std::fstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "Error: Failed to open file: " << fileName << std::endl;
        return;
    }

    std::string curLine;

    // these will be stored in the file as I.AccessoryName where I is the item name
    std::string itemName = item.getName();
    std::string itemPrefix = itemName + ".";

    while (std::getline(file, curLine))
    {
        std::stringstream ss(curLine);
        std::string aName;
        double aPrice;
        ss >> aName >> aPrice;

        // if the accessory name starts with the item name, then it is an accessory for that item
        if (aName.find(itemPrefix) == 0)
        {
            // remove the item name from the accessory name
            aName.erase(0, itemPrefix.length());

            // create the accessory
            if (aName == "Extension")
            {
                //items.push_back(new RollerWithExtension(&item));
            }
            else if (aName == "Dispenser")
            {
                //items.push_back(new TapeWithDispenser(&item));
            }
            else
            {
                std::cout << "Error: Unknown accessory '" << aName << "', found in: " << fileName << std::endl;
            }
        }
    }
}