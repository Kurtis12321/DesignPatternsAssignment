#include "Item.h"

// used to get the accessories for a specific item
std::vector<Item*> Item::getAccessories()
{
    std::vector<Item*> accessories;

    ReadAccessoriesFromFile(this->branchName + ".accessories", *this, accessories);

    return accessories;
}

// This function will read the accessories for a specific item from a file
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
            else if (aName == "ShortNails")
            {
                items.push_back(new ShortNails(new Hammer));
            }
            else if (aName == "LongNails")
            {
                items.push_back(new LongNails(new Hammer));
            }
            else if (aName == "Screws")
            {
                items.push_back(new Screws(new Screwdriver));
            }
            else if (aName == "DrillBits")
            {
                items.push_back(new DrillBits(new Drill));
            }
            else if (aName == "Bolts")
            {
                items.push_back(new Bolts(new Wrench));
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
// ---------- Hammer --------------
// -----------------------------------
std::string Hammer::getName()
{
    return "Hammer";
}

double Hammer::getPrice()
{
    return 2.99;
}


// -----------------------------------
// ---------- Screwdriver --------------
// -----------------------------------
std::string Screwdriver::getName()
{
    return "Screwdriver";
}

double Screwdriver::getPrice()
{
    return 1.99;
}


// -----------------------------------
// ---------- Drill --------------
// -----------------------------------
std::string Drill::getName()
{
    return "Drill";
}

double Drill::getPrice()
{
    return 4.99;
}


// -----------------------------------
// ---------- Saw --------------
// -----------------------------------
std::string Saw::getName()
{
    return "Saw";
}

double Saw::getPrice()
{
    return 3.99;
}


// -----------------------------------
// ---------- Wrench --------------
// -----------------------------------
std::string Wrench::getName()
{
    return "Wrench";
}

double Wrench::getPrice()
{
    return 2.99;
}


// -----------------------------------
// ---------- Pliers --------------
// -----------------------------------
std::string Pliers::getName()
{
    return "Pliers";
}

double Pliers::getPrice()
{
    return 1.99;
}


// -----------------------------------
// ---------- Spanner --------------
// -----------------------------------
std::string Spanner::getName()
{
    return "Spanner";
}

double Spanner::getPrice()
{
    return 2.99;
}


// -----------------------------------
// ---------- Chisel --------------
// -----------------------------------
std::string Chisel::getName()
{
    return "Chisel";
}

double Chisel::getPrice()
{
    return 1.99;
}

// -----------------------------------
// ----------- ACCESSORIES -----------
// -----------------------------------
std::string Extension::getName()
{
    return item->getName() + " with extension";
}

double Extension::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string Dispenser::getName()
{
    return item->getName() + " with dispenser";
}

double Dispenser::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string ShortNails::getName()
{
    return item->getName() + " with short nails";
}

double ShortNails::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string LongNails::getName()
{
    return item->getName() + " with long nails";
}

double LongNails::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string Screws::getName()
{
    return item->getName() + " with screws";
}

double Screws::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string DrillBits::getName()
{
    return item->getName() + " with drill bits";
}

double DrillBits::getPrice()
{
    return item->getPrice() + 1.99;
}

std::string Bolts::getName()
{
    return item->getName() + " with bolts";
}

double Bolts::getPrice()
{
    return item->getPrice() + 1.99;
}