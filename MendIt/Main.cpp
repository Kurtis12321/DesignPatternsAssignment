#include "Includes.h"

#include "Item.h"
#include "ItemFactory.h"
#include "Observer.h"
#include "Order.h"

#include <regex> // For regular expressions (used to validate email addresses)

#include "Windows.h" // For SetConsoleOutputCP

void getBranchChoice(int &bChoice, bool& online); // Function to get the user's branch choice
void saveOrderToFile(Order* order); // Function to save the user's order to a file

const std::string G_ORDER_FILE_PATH = "orders.txt"; // Global, Path to the file where the orders will be saved to

int main()
{
    SetConsoleOutputCP(CP_UTF8); //Set the console to output UTF-8 characters (so we can display the £ symbol)

    srand(static_cast<unsigned int>(time(nullptr))); // Seed the random number generator (used to generate the order ID)
    
    // Create the hardware outlet branches
    ItemFactory* treforestFactory = new TreforestItemFactory();
    ItemFactory* pontypriddFactory = new PontypriddItemFactory();
    ItemFactory* cardiffFactory = new CardiffItemFactory();

    // Create a delivery status object, which will be used to notify the user of their order status
    DeliveryStatus* deliveryStatus = new DeliveryStatus();

    OnlineDelivery* onlineObserver = nullptr; // Create a pointer to be used for the online delivery observer
    OverTheCounterDelivery* otcObserver = nullptr; // Create a pointer to be used for the over the counter delivery observer

    // Object to store the user's order
    Order* order = nullptr;

    // Flag to determine if the user wants to continue using the program
    bool running = true;

    bool isOnline = false; // Flag to determine if the user is ordering online or in store
    bool orderSuccessful = false; // Flag to determine if the user's order was successful
    int branchChoice = 0; // Variable to store the number of the branch the user has chosen

    getBranchChoice(branchChoice, isOnline);
    
    std::vector<Item*> cartItems; // Vector to store the items the user has added to their cart

    // If the user is ordering online, ask them for their email address and create an online delivery observer
    if (isOnline)
    {
        std::cout << "Please enter an email address to associate with your order: ";
        std::string email;
        std::cin >> email;

        // Validate the email address using a regular expression
        while (!std::regex_match(email, std::regex("([a-zA-Z0-9_\\-\\.]+)@([a-zA-Z0-9_\\-\\.]+)\\.([a-zA-Z]{2,5})")))
        {
            std::cout << "Invalid email address. Please enter a valid email address: ";
            std::cin >> email;
        }
        
        onlineObserver = new OnlineDelivery(email); // Create the online delivery observer

        deliveryStatus->registerObserver(onlineObserver); // Register the online delivery observer with the delivery status object
    }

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
            std::cout << "Invalid branch choice." << std::endl;
            continue; // Restart the loop
        }

        if (!isOnline) // if the order is an otc then create the otc observer
        {
			otcObserver = new OverTheCounterDelivery(branchName); // Create the over the counter delivery observer
            deliveryStatus->registerObserver(otcObserver);
        }
        
        // Display the catalog of items available at the chosen branch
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

        // Process the user's choice
        switch (choice)
        {
        case 1: // Add an item to the user's cart
            {
                std::cout << "Enter the number of the item you would like to add to your cart: ";
                int itemChoice;
                std::cin >> itemChoice;
                if (itemChoice < 1 || itemChoice > items.size()) // Check if the user has entered a valid item number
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
                        
                        while (accessoryChoice != 'y' && accessoryChoice != 'n') // Check if the user has entered a valid choice
                        {
                            std::cout << "Invalid choice. Please enter 'y' or 'n': ";
                            std::cin >> accessoryChoice;
                            accessoryChoice = std::tolower(accessoryChoice);
                        }

                        // If the user has chosen to add an accessory, ask them which one they would like to add
                        if (accessoryChoice == 'y')
                        {
                            std::cout << "Enter the number of the accessory you would like to add to your cart: ";
                            int accessoryNum;
                            std::cin >> accessoryNum;

                            while (accessoryNum < 1 || accessoryNum > accessories.size()) // loop until the user enters a valid choice
                            {
                                std::cout << "Invalid choice. Please enter a number between 1 and " << accessories.
                                    size() << "." << std::endl;
                                std::cout << "Enter the number of the accessory you would like to add to your cart: ";
                                std::cin >> accessoryNum;
                            }

                            // Add the item and the accessory to the user's cart
                            cartItems.push_back(accessories[accessoryNum - 1]);
                            std::cout << accessories[accessoryNum - 1]->getName() << " added to your cart." << std::endl;
                        }
                        else if (accessoryChoice == 'n') // If the user has chosen not to add an accessory, only add the item to the cart
                        {
                            cartItems.push_back(items[itemChoice - 1]);
                            std::cout << items[itemChoice - 1]->getName() << " added to your cart." << std::endl;
                        }
                    }
                    else // If there are no accessories available, add the item to the cart
                    {
                        cartItems.push_back(items[itemChoice - 1]);
                        std::cout << items[itemChoice - 1]->getName() << " added to your cart." << std::endl;
                    }
                }
                break;
            }
        case 2: // Remove an item from the user's cart
            {
                if (cartItems.empty()) // Check if the user's cart is empty
                {
                    std::cout << "Your cart is empty." << std::endl;
                }
                else // If the cart is not empty, display the items in the cart and ask the user which item they would like to remove
                {
                    std::cout << "Enter the number of the item you would like to remove from your cart (or enter 0 to return): ";
                    int itemChoice;
                    std::cin >> itemChoice;
                    bool leave = false; // flag to leave the loop

                    while ((itemChoice < 1 || itemChoice > cartItems.size()) && !leave) // loop until the user enters a valid choice
                    {
						if (itemChoice == 0) // If the user has chosen to return to the main menu, set the flag to true
						{
							leave = true;
						}
                        else // do this here to prevent seeing it an extra time before leaving the loop
                        {
                            std::cout << "Invalid choice. Please enter a number between 1 and " << cartItems.size() << "." << std::endl;
                            std::cout << "Or enter 0 to return to the main menu." << std::endl;
                            std::cout << "Enter the number of the item you would like to remove from your cart: ";
                            std::cin >> itemChoice;
                        }
                    }
                    
                    if (itemChoice != 0) // If the user hasn't chosen to return to the main menu, remove the item from the cart
                    {
                        std::cout << cartItems[itemChoice - 1]->getName() << " removed from your cart." << std::endl;
                        cartItems.erase(cartItems.begin() + itemChoice - 1);
                    }
                }
                break;
            }
        case 3: // Cancel the user's order
            {
                std::cout << "Are you sure you want to cancel your order? (y/n): ";
                char cancelChoice;
                std::cin >> cancelChoice;
                cancelChoice = std::tolower(cancelChoice);
                
                while (cancelChoice != 'y' && cancelChoice != 'n') // Check if the user has entered a valid choice
                {
                    std::cout << "Invalid choice. Please enter 'y' or 'n': ";
                    std::cin >> cancelChoice;
                    cancelChoice = std::tolower(cancelChoice);
                }
                
                std::cout << "Order cancelled." << std::endl;
                cartItems.clear(); // Clear the user's cart
                break;
            }
        case 4: // Checkout and pay
            {
                if (cartItems.empty()) // Check if the user's cart is empty
                {
                    std::cout << "Your cart is empty." << std::endl;
                }
                else
                {
                    // Calculate the total cost of the order
                    double totalCost = 0;
                    for (int i = 0; i < cartItems.size(); i++)// loop through the items in the cart and add their prices together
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

                        order = new Order(orderID); // Instantiate a new order object
                        order->setBranch(branchName); // Set the branch for the order
                        for (int i = 0; i < cartItems.size(); i++) // Add the items in the user's cart to the order cart
                        {
                            order->getCart().addItem(cartItems[i]);
                        }

                        // Clear the user's cart
                        cartItems.clear();

                        // Update the delivery status to show that the order has been received
                        deliveryStatus->setStatus("Your order was received. Order ID: " + orderID);

                        orderSuccessful = true; // Set the orderSuccessful flag to true
                        running = false; // Set the running flag to false to proceed to the next stage of the checkout
                    }
                    else
                    {
                        std::cout << "Order cancelled." << std::endl;
                    }
                }
                break;
            }
        case 5: // Change branch
            {
                std::cout << "Are you sure you want to change branch? (y/n): ";
                char confirmChoice;
                std::cin >> confirmChoice;
                confirmChoice = std::tolower(confirmChoice);

                while (confirmChoice != 'y' && confirmChoice != 'n') // Check if the user has entered a valid choice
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
        case 6: // Exit the program
            {
                std::cout << "Exiting program..." << std::endl;
                running = false;
                break;
            }
        default:
            std::cout << "Invalid choice. Please enter a number between 1 and 6." << std::endl;
        }
    }

    // If the order was successful, display the delivery status and simulate delivery
    if (orderSuccessful)
    {
        deliveryStatus->setStatus("Your order was successful. Order ID: " + order->getOrderID());
        if (isOnline) // If the user chose to order online, simulate delivery
        {
            // simulate delivery
            deliveryStatus->setStatus("Your order is being processed. Order ID: " + order->getOrderID());
            deliveryStatus->setStatus("Your order is being dispatched. Order ID: " + order->getOrderID());
            deliveryStatus->setStatus("Your order is being delivered. Order ID: " + order->getOrderID());
            deliveryStatus->setStatus("Your order has been delivered. Order ID: " + order->getOrderID());
        }
        else // otherwise, simulate collection
        {
            deliveryStatus->setStatus("Your order is ready for collection. Order ID: " + order->getOrderID());
        }

        saveOrderToFile(order);
    }

    // Clean up memory (delete all dynamically allocated objects)
    delete treforestFactory;
    delete pontypriddFactory;
    delete cardiffFactory;
    delete order;
    delete deliveryStatus;
    delete onlineObserver;
    delete otcObserver;

    return 0;
}

// Function to get the user's branch choice
void getBranchChoice(int& bChoice, bool& online)
{
    bChoice = 0; // Reset the branch choice to 0 so that the loop runs at least once
    
    while (bChoice < 1 || bChoice > 3) // Loop until the user enters a valid choice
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

    // Set the online flag to true if the user chose to shop online
    if (shopChoice == 'o')
    {
        online = true;
    }
    else
    {
        online = false;
    }
}

// Function to append new order data to the end of a file
void saveOrderToFile(Order* order)
{
    // Open the file in append mode
    std::ofstream file;
    file.open(G_ORDER_FILE_PATH, std::ios::app);

    // Write the order data to the file
    file << "ORDER ID: " << order->getOrderID() << std::endl;
    file << "Branch: " << order->getBranch() << std::endl;
    file << "Number of items in order: " << order->getCart().getSize() << std::endl;
    file << "Total cost: £" << order->getCart().getTotalPrice() << std::endl;
    file << std::endl;

    // Close the file
    file.close();
}
