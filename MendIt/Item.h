#ifndef ITEM_H
#define ITEM_H

#include "Includes.h"

#include "Utils.h"

class Item
{
public:
    std::string branchName = "";

    Item() = default;
    Item(std::string bName) { branchName = bName; };
    virtual ~Item() = default;
    virtual std::string getName() = 0;
    virtual double getPrice() = 0;

    std::vector<Item*> getAccessories();
};

class Brush : public Item
{
public:

    std::string getName() override;
    double getPrice() override;
};

class Roller : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
};

class Tape : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
};

class ItemDecorator : public Item
{
protected:
    Item* item;
public:
    ItemDecorator(Item* item) : item(item) {}
    virtual std::string getName() override = 0;
    virtual double getPrice() override = 0;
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
