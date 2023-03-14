#include "Item.h"

std::vector<Item*> Item::getAccessories()
{
    std::vector<Item*> accessories;

    ReadAccessoriesFromFile(this->branchName + ".accessories", *this, accessories);

    return accessories;
}

void Item::ReadAccessoriesFromFile(std::string fileName, Item& item, std::vector<Item*>& items)
{
    std::fstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "Error: Failed to open file: " << fileName << std::endl;
        return;
    }

    std::string curLine;

    // these will be stored in the file as I.AccessoryName where I is the item name
    std::string itemPrefix = item.getName() + ".";
    std::cout << "DEBUG: ITEM PREFIX: " << itemPrefix << std::endl;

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
                items.push_back(new Extension(new Roller));
            }
            else if (aName == "Dispenser")
            {
                items.push_back(new Dispenser(new Tape));
            }
            else
            {
                std::cout << "Error: Unknown accessory '" << aName << "', found in: " << fileName << std::endl;
            }
        }
    }
}

// -----------------------------------
// ------------- BRUSH ---------------
// -----------------------------------
std::string Brush::getName()
{
    return "Brush";
}

double Brush::getPrice()
{
    return 3.99;
}

// -----------------------------------
// ------------ ROLLER ---------------
// -----------------------------------
std::string Roller::getName()
{
    return "Roller";
}

double Roller::getPrice()
{
    return 5.99;
}

// -----------------------------------
// -------------- Tape ---------------
// -----------------------------------
std::string Tape::getName()
{
    return "Tape";
}

double Tape::getPrice()
{
    return 1.99;
}

// -----------------------------------
// ----------- ACCESSORIES -----------
// -----------------------------------
std::string RollerWithExtension::getName()
{
    return item->getName() + " with extension";
}

double RollerWithExtension::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string TapeWithDispenser::getName()
{
    return item->getName() + " with dispenser";
}

double TapeWithDispenser::getPrice()
{
    return item->getPrice() + 1.99;
}
