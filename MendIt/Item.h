#ifndef ITEM_H
#define ITEM_H

#include "Includes.h"

class Item
{
public:
    virtual ~Item() = default;
    virtual std::string getName() = 0;
    virtual double getPrice() = 0;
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

#endif  // ITEM_H
