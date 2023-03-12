#include "ItemFactory.h"

Item* TreforestItemFactory::CreateItem()
{
    const int random = rand() % 2;

    switch(random)
    {
    case 0:
        return new Brush();
    case 1:
        return new Roller();
    default:
        return new Tape();
    }
}

Item* PontypriddItemFactory::CreateItem()
{
    const int random = rand() % 2;

    switch(random)
    {
    case 0:
        return new Tape();
    case 1:
        return new Brush();
    default:
        return new Roller();
    }
}
