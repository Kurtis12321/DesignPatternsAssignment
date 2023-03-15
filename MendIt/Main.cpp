#include "Includes.h"

#include "Item.h"
#include "ItemFactory.h"
#include "Observer.h"
#include "Order.h"

#include "Windows.h" // For SetConsoleOutputCP

void getBranchChoice(int &bChoice, bool& online); // Function to get the user's branch choice

int main()
{
    SetConsoleOutputCP(CP_UTF8); //Set the console to output UTF-8 characters (so we can display the £ symbol)

    // Create the hardware outlet branches
    ItemFactory* treforestFactory = new TreforestItemFactory();
    ItemFactory* pontypriddFactory = new PontypriddItemFactory();
    ItemFactory* cardiffFactory = new CardiffItemFactory();

    DeliveryStatus* deliveryStatus = new DeliveryStatus();

    OnlineDelivery* onlineObserver = nullptr; // Create a pointer to be used for the online delivery observer
    OverTheCounterDelivery* otcObserver = nullptr; // Create a pointer to be used for the over the counter delivery observer

    Order* order = nullptr;
    
    bool running = true;

    bool isOnline = false; // Flag to determine if the user is ordering online or in store
    bool orderSuccessful = false; // Flag to determine if the user's order was successful
    int branchChoice = 0;

    getBranchChoice(branchChoice, isOnline);
    
    // Create a vector to store the items in the user's cart
    std::vector<Item*> cartItems;
    
    if (isOnline)
    {
        std::cout << "Please enter an email address to associate with your order: ";
        std::string email;
        std::cin >> email;
        onlineObserver = new OnlineDelivery(email);

        deliveryStatus->registerObserver(onlineObserver);
    }
    
    while (running)
    {
        //clear the screen
        system("cls");

        std::cout << "DEBUG : branchChoice = " << branchChoice << std::endl;
        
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
            std::cout << "Invalid branch choice." << std::endl;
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
        std::cout << "5. Switch branch" << std::endl;
        std::cout << "6. Exit" << std::endl;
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

                        // Convert the user's choice to lowercase
                        accessoryChoice = std::tolower(accessoryChoice);

                        // If the user wants to add an accessory, add it to their cart

                        while (accessoryChoice != 'y' && accessoryChoice != 'n')
                        {
                            std::cout << "Invalid choice. Please enter 'y' or 'n': ";
                            std::cin >> accessoryChoice;
                            accessoryChoice = std::tolower(accessoryChoice);
                        }
                        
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
                        else if (accessoryChoice == 'n')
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

                    while (itemChoice < 1 || itemChoice > cartItems.size())
                    {
                        std::cout << "Invalid choice. Please enter a number between 1 and " << cartItems.size() << "." << std::endl;
                        std::cout << "Or enter 0 to return to the main menu." << std::endl;
                        std::cout << "Enter the number of the item you would like to remove from your cart: ";
                        std::cin >> itemChoice;
                    }
                    
                    if (itemChoice != 0)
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
                    confirmChoice = std::tolower(confirmChoice);
                    if (confirmChoice == 'y')
                    {
                        // Generate an order ID for the user's order
                        std::string orderID = "ORD" + std::to_string(rand() % 10000);

                        // make an order thing here ***********************
                        order = new Order(orderID);
                        order->setOrderID(orderID);
                        for (int i = 0; i < cartItems.size(); i++)
                        {
                            order->getCart().addItem(cartItems[i]);
                        }

                        // Clear the user's cart
                        cartItems.clear();

                        deliveryStatus->setStatus("Your order was received. Order ID: " + orderID);

                        orderSuccessful = true;

                        running = false;
                    }
                    else
                    {
                        std::cout << "Order cancelled." << std::endl;
                    }
                }
                break;
            }
        case 5:
            {   // Change the user's branch
                std::cout << "Are you sure you want to change branch? (y/n): ";
                char confirmChoice;
                std::cin >> confirmChoice;
                confirmChoice = std::tolower(confirmChoice);

                while (confirmChoice != 'y' && confirmChoice != 'n')
                {
                    std::cout << "Invalid choice. Please enter 'y' or 'n': ";
                    std::cin >> confirmChoice;
                    confirmChoice = std::tolower(confirmChoice);
                }

                // if they choose yes then get the branch choice and clear the cart
                if (confirmChoice == 'y')
                {
                    getBranchChoice(branchChoice, isOnline);
                    cartItems.clear();
                }
                break;
            }
        case 6:
            {
                // Exit the program
                std::cout << "Exiting program..." << std::endl;
                running = false;
                break;
            }
        default:
            std::cout << "Invalid choice. Please enter a number between 1 and 6." << std::endl;
        }
    }

    if (orderSuccessful)
    {
       deliveryStatus->setStatus("Your order was successful. Order ID: " + order->getOrderID());
    }

    // Clean up memory
    delete treforestFactory;
    delete pontypriddFactory;
    delete cardiffFactory;

    return 0;
}

void getBranchChoice(int& bChoice, bool& online)
{
    // Display the main menu
    bChoice = 0;
    
    while (bChoice < 1 || bChoice > 3)
    {
        std::cout << "Select a branch:" << std::endl;
        std::cout << "1. Treforest" << std::endl;
        std::cout << "2. Pontypridd" << std::endl;
        std::cout << "3. Cardiff" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> bChoice;
    }

    // Determine if the user wants to shop online or in-store
    std::cout << "Would you like to shop online or in-store? (o/i): ";
    char shopChoice;
    std::cin >> shopChoice;
    shopChoice = std::tolower(shopChoice);

    while (shopChoice != 'o' && shopChoice != 'i')
    {
        std::cout << "Invalid choice. Please enter 'o' or 'i': ";
        std::cin >> shopChoice;
        shopChoice = std::tolower(shopChoice);
    }

    if (shopChoice == 'o')
    {
        online = true;
    }
    else
    {
        online = false;
    }
}
