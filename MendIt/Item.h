#ifndef ITEM_H
#define ITEM_H

#include "Includes.h"

class Item
{
public:
    virtual ~Item() = default;
    virtual std::string getName() = 0;
    virtual double getPrice() = 0;
    virtual std::vector<Item*> getAccessories() = 0;
};

class Brush : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
    std::vector<Item*> getAccessories() override;
};

class Roller : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
    std::vector<Item*> getAccessories() override;
};

class Tape : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
    std::vector<Item*> getAccessories() override;
};

class ItemDecorator : public Item
{
protected:
    Item* item;
public:
    ItemDecorator(Item* item) : item(item) {}
    virtual std::string getName() override;
    virtual double getPrice() override;
};

class RollerWithExtension : public ItemDecorator
{
public:
    RollerWithExtension(Roller* item) : ItemDecorator(item) {}
    std::string getName() override;
    double getPrice() override;
};

class TapeWithDispenser : public ItemDecorator
{
public:
    TapeWithDispenser(Tape* item) : ItemDecorator(item) {}
    std::string getName() override;
    double getPrice() override;
};

#endif  // ITEM_H
