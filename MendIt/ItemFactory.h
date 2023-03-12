#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H

#include "Includes.h"

class ItemFactory
{
public:
    virtual ~ItemFactory() = default;
    virtual Item* CreateItem() = 0;
};

class TreforestItemFactory : public ItemFactory
{
public:
    Item* CreateItem() override;
};

class PontypriddItemFactory : public ItemFactory
{
public:
    Item* CreateItem() override;
};

#endif  // ITEMFACTORY_H
