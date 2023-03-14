#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H

#include "Item.h"

#include "Includes.h"

class ItemFactory
{
public:
    virtual ~ItemFactory() = default;
    virtual std::vector<Item*> GetItems() = 0;

protected:
    void ReadItemsFromFile(std::string fileName, std::vector<Item*>& items);
};

class TreforestItemFactory : public ItemFactory
{
public:
    std::vector<Item*> GetItems() override;
};

class PontypriddItemFactory : public ItemFactory
{
public:
    std::vector<Item*> GetItems() override;
};

class CardiffItemFactory : public ItemFactory
{
public:
    std::vector<Item*> GetItems() override;
};

#endif  // ITEMFACTORY_H
