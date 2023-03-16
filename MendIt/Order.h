#ifndef ORDER_H
#define ORDER_H

#include "Includes.h"

#include "Item.h"

// Cart class used to store the items in the cart
class Cart
{
    std::vector <Item*> m_items; // vector to store the items in the cart

public:
    void addItem(Item* item) { m_items.push_back(item); } // add an item to the cart
    int getSize() { return m_items.size(); } // get the size of the cart
    double getTotalPrice() // get the total price of the items in the cart
    {
        // loop through the items in the cart and add the price of each item to the total price
        double totalPrice = 0;
        for (auto item : m_items)
        {
            totalPrice += item->getPrice();
        }
        return totalPrice;
    }
};

// Order class used to store the order details
class Order
{
private:
    std::string m_branch;
    Cart m_cart;
    std::string m_orderID;

public:
    Order(std::string orderID) : m_orderID(orderID){}

    std::string getBranch() { return m_branch; }
    Cart& getCart() { return m_cart; }
    std::string getOrderID() { return m_orderID; }
    void setBranch(std::string branch) { m_branch = branch; }
};

#endif // ORDER_H