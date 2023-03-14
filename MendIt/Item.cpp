#include "Item.h"

std::string Brush::getName()
{
    return "Brush";
}

double Brush::getPrice()
{
    return 3.99;
}

std::vector<Item*> Brush::getAccessories()
{
    std::vector<Item*> accessories;

}



std::string Roller::getName()
{
    return "Roller";
}

double Roller::getPrice()
{
    return 5.99;
}

std::string Tape::getName()
{
    return "Tape";
}

double Tape::getPrice()
{
    return 1.99;
}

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
