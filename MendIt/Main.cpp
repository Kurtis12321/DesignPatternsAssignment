#include "Includes.h"

#include "Item.h"
#include "ItemFactory.h"

#include "Windows.h" // For SetConsoleOutputCP

int main()
{
    SetConsoleOutputCP(CP_UTF8); //Set the console to output UTF-8 characters (so we can display the £ symbol)

    // Create the hardware outlet branches
    ItemFactory* treforestFactory = new TreforestItemFactory();
    ItemFactory* pontypriddFactory = new PontypriddItemFactory();
    ItemFactory* cardiffFactory = new CardiffItemFactory();

    bool running = true;

    // Display the main menu
    int branchChoice = 0;
    while (branchChoice < 1 || branchChoice > 3)
    {
        std::cout << "Select a branch:" << std::endl;
        std::cout << "1. Treforest" << std::endl;
        std::cout << "2. Pontypridd" << std::endl;
        std::cout << "3. Cardiff" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> branchChoice;
    }

    // Create a vector to store the items in the user's cart
    std::vector<Item*> cartItems;

    while (running)
    {
        //clear the screen
        system("cls");

        // Select the factory for the chosen branch
        ItemFactory* selectedFactory;
        std::string branchName;
        switch (branchChoice)
        {
        case 1:
            selectedFactory = treforestFactory;
            branchName = "Treforest";
            break;
        case 2:
            selectedFactory = pontypriddFactory;
            branchName = "Pontypridd";
            break;
        case 3:
            selectedFactory = cardiffFactory;
            branchName = "Cardiff";
            break;
        default:
            std::cout << "Invalid choice." << std::endl;
            continue;
        }

        // Display the menu of available items to the user
        std::vector<Item*> items = selectedFactory->GetItems();
        std::cout << "Available items at " << branchName << ":" << std::endl;
        for (int i = 0; i < items.size(); i++)
        {
            std::cout << i + 1 << ". " << items[i]->getName() << " (£" << items[i]->getPrice() << ")" << std::endl;
        }
        std::cout << std::endl;

        // Display the current items in the user's cart
        if (cartItems.size() > 0)
        {
            std::cout << "Items in your cart:" << std::endl;
            for (int i = 0; i < cartItems.size(); i++)
            {
                std::cout << i + 1 << ". " << cartItems[i]->getName() << " (£" << cartItems[i]->getPrice() << ")" << std::endl;
            }
            std::cout << std::endl;
        }

        // Display the menu of options to the user
        std::cout << "Select an option:" << std::endl;
        std::cout << "1. Add an item to your cart" << std::endl;
        std::cout << "2. Remove an item from your cart" << std::endl;
        std::cout << "3. Cancel your order" << std::endl;
        std::cout << "4. Checkout and pay" << std::endl;
        std::cout << "Enter your choice: ";
        int choice;
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            {
                // Add an item to the user's cart
                std::cout << "Enter the number of the item you would like to add to your cart: ";
                int itemChoice;
                std::cin >> itemChoice;
                if (itemChoice < 1 || itemChoice > items.size())
                {
                    std::cout << "Invalid choice. Please enter a number between 1 and " << items.size() << "." << std::endl;
                }
                else
                {
                    // Check if the item has any accessories available
                    std::vector<Item*> accessories = items[itemChoice - 1]->getAccessories();

                    // If there are accessories, display them to the user
                    if (accessories.size() > 0)
                    {
                        std::cout << "Accessories available for this item:" << std::endl;
                        for (int i = 0; i < accessories.size(); i++)
                        {
                            std::cout << i + 1 << ". " << accessories[i]->getName() << " (£" << accessories[i]->
                                getPrice() << ")" << std::endl;
                        }

                        // Ask the user if they would like to add an accessory to their order
                        std::cout << "Would you like to add an accessory to your order? (y/n): ";
                        char accessoryChoice;
                        std::cin >> accessoryChoice;

                        // If the user wants to add an accessory, add it to their cart
                        if (accessoryChoice == 'y')
                        {
                            std::cout << "Enter the number of the accessory you would like to add to your cart: ";
                            int accessoryNum;
                            std::cin >> accessoryNum;

                            while (accessoryNum < 1 || accessoryNum > accessories.size())
                            {
                                std::cout << "Invalid choice. Please enter a number between 1 and " << accessories.
                                    size() << "." << std::endl;
                                std::cout << "Enter the number of the accessory you would like to add to your cart: ";
                                std::cin >> accessoryNum;
                            }

                            cartItems.push_back(accessories[accessoryNum - 1]);
                            std::cout << accessories[accessoryNum - 1]->getName() << " added to your cart." << std::endl;
                        }
                        else
                        {
                            cartItems.push_back(items[itemChoice - 1]);
                            std::cout << items[itemChoice - 1]->getName() << " added to your cart." << std::endl;
                        }
                    }
                    else
                    {
                        cartItems.push_back(items[itemChoice - 1]);
                        std::cout << items[itemChoice - 1]->getName() << " added to your cart." << std::endl;
                    }
                }
                break;
            }
        case 2:
            {
                // Remove an item from the user's cart
                if (cartItems.empty())
                {
                    std::cout << "Your cart is empty." << std::endl;
                }
                else
                {
                    std::cout << "Enter the number of the item you would like to remove from your cart: ";
                    int itemChoice;
                    std::cin >> itemChoice;
                    if (itemChoice < 1 || itemChoice > cartItems.size())
                    {
                        std::cout << "Invalid choice. Please enter a number between 1 and " << cartItems.size() << "." << std::endl;
                    }
                    else
                    {
                        std::cout << cartItems[itemChoice - 1]->getName() << " removed from your cart." << std::endl;
                        cartItems.erase(cartItems.begin() + itemChoice - 1);
                    }
                }
                break;
            }
        case 3:
            {
                // Cancel the user's order
                std::cout << "Order cancelled." << std::endl;
                cartItems.clear();
                break;
            }
        case 4:
            {
                // Checkout and pay for the user's order
                if (cartItems.size() == 0)
                {
                    std::cout << "Your cart is empty." << std::endl;
                }
                else
                {
                    // Calculate the total cost of the order
                    double totalCost = 0;
                    for (int i = 0; i < cartItems.size(); i++)
                    {
                        totalCost += cartItems[i]->getPrice();
                    }
                    // Display the total cost
                    std::cout << "Total cost: £" << totalCost << std::endl;

                    // Prompt the user to confirm their order
                    std::cout << "Would you like to confirm your order? (y/n): ";
                    char confirmChoice;
                    std::cin >> confirmChoice;
                    if (confirmChoice == 'y' || confirmChoice == 'Y')
                    {
                        // Generate an order ID for the user's order
                        std::string orderID = "ORD" + std::to_string(rand() % 10000);

                        // make an order thing here ***********************

                        // Clear the user's cart
                        cartItems.clear();
                    }
                    else
                    {
                        std::cout << "Order cancelled." << std::endl;
                    }
                }
                break;
            }
        default:
            std::cout << "Invalid choice. Please enter a number between 1 and 4." << std::endl;
        }
    }

    // Clean up memory
    delete treforestFactory;
    delete pontypriddFactory;
    delete cardiffFactory;

    return 0;
}
