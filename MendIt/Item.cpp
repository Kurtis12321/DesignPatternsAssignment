#include "Item.h"

std::vector<Item*> Item::getAccessories()
{
    std::vector<Item*> accessories;

    Utils::ReadAccessoriesFromFile(this->branchName + ".accessories", *this, accessories);

    return accessories;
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
