#ifndef ITEM_H
#define ITEM_H

#include "Includes.h"

#include "Utils.h"

class Item
{
public:
    std::string branchName = "";

    Item() = default;
    Item(std::string bName) { branchName = bName; }
    virtual ~Item() = default;
    virtual std::string getName() = 0;
    virtual double getPrice() = 0;

    std::vector<Item*> getAccessories();

protected:
    void ReadAccessoriesFromFile(std::string fileName, Item& item, std::vector<Item*>& items);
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

class Hammer : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
};

class Screwdriver : public Item
{
public:
    std::string getName() override;
    double getPrice() override;
};

class Saw : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Drill : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Chisel : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Wrench : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Pliers : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Spanner : public Item
{
    std::string getName() override;
    double getPrice() override;
};

class Accessory : public Item
{
protected:
    Item* item;

public:
    Accessory(Item* item) : item(item){}

    std::string getName() override = 0;
    double getPrice() override = 0;
};

class Extension : public Accessory
{
public:
    Extension(Roller* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class Dispenser : public Accessory
{
public:
    Dispenser(Tape* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class ShortNails : public Accessory
{
public:
    ShortNails(Hammer* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class LongNails : public Accessory
{
public:
    LongNails(Hammer* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class Screws : public Accessory
{
public:
    Screws(Screwdriver* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class DrillBits : public Accessory
{
public:
    DrillBits(Drill* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

class Bolts : public Accessory
{
public:
    Bolts(Wrench* item) : Accessory(item){}

    std::string getName() override;
    double getPrice() override;
};

#endif  // ITEM_H
