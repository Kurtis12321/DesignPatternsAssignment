#ifndef ORDER_H
#define ORDER_H

#include "Includes.h"

#include "Item.h"

class Cart
{
    std::vector <Item*> m_items;

public:
    void addItem(Item* item) { m_items.push_back(item); }
};

class Order
{
private:
    std::string m_branch;
    Cart m_cart;
    std::string m_orderID;

public:
    Order(std::string branch) : m_branch(branch){}

    std::string getBranch() { return m_branch; }
    Cart& getCart() { return m_cart; }
    std::string getOrderID() { return m_orderID; }
    void setOrderID(std::string id) { m_orderID = id; }
};

#endif // ORDER_H