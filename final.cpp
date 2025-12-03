#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Product {
    int id;
    string name;
    double price;
    int stock;
};

struct CartItem {
    int productId;
    string name;
    double price;
    int quantity;
    string temperature;
};

struct Order {
    int customerId;
    vector<CartItem> items;
    double totalAmount;
};

class RetailSystem {
private:
    map<int, Product> inventory;
    vector<CartItem> customer_cart;

    int next_customer_id = 1;
    vector<Order> completed_orders;

    const int STAFF_CODE = 261505;

    void initializeInventory() {
        inventory = {

            {101, {101, "Sandwiches", 7.50, 20}},
            {102, {102, "Cookies", 3.00, 50}},
            {103, {103, "Brokies", 4.50, 30}},
            {104, {104, "Waffles", 6.00, 25}},
            {105, {105, "Mini Donuts", 2.00, 60}},


            {201, {201, "Americano (Hot & Cold)", 4.00, 99}},
            {202, {202, "Latte (Hot & Cold)", 5.50, 99}},
            {203, {203, "Spanish Latte (Hot & Cold)", 6.00, 99}},
            {204, {204, "Mocha (Hot & Cold)", 6.50, 99}},
            {205, {205, "Brewed Coffee/Cold Brew (Hot & Cold)", 4.50, 99}},
            {206, {206, "Caramel Macchiato (Hot & Cold)", 6.25, 99}},
            {207, {207, "Vietnamese Coffee (Hot & Cold)", 6.75, 99}},
            {208, {208, "Macchiato (Hot & Cold)", 5.75, 99}},
            {209, {209, "Salted Caramel Coffee (Hot & Cold)", 6.50, 99}},
            {210, {210, "Hazelnut Coffee (Hot & Cold)", 6.25, 99}},
            {211, {211, "Cho-coffee (Hot & Cold)", 7.00, 99}},


            {301, {301, "Salted Caramel Cream (Hot & Cold)", 6.00, 99}},
            {302, {302, "Biscoff Cream (Hot & Cold)", 6.50, 99}},
            {303, {303, "Chocolate Cream (Hot & Cold)", 5.00, 99}},


            {401, {401, "Black Tea (Hot & Cold)", 3.50, 99}},
            {402, {402, "Tea Latte (Hot & Cold)", 5.00, 99}},
            {403, {403, "Fruit Tea (Hot & Cold)", 4.50, 99}},
            {404, {404, "Green Tea (Hot & Cold)", 3.50, 99}}
        };
    }

    int getIntInput() {
        int value;
        while (!(cin >> value)) {
            cout << "Invalid input. Please enter a number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }

    double getDoubleInput() {
        double value;
        while (!(cin >> value)) {
            cout << "Invalid input. Please enter a numerical value: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }

    int getNextAvailableId(int category_base) const {
        int max_id = category_base + 1;
        int max_allowed = category_base + 99;

        for (const auto& pair : inventory) {
            int current_id = pair.first;
            if (current_id > category_base && current_id <= max_allowed) {
                if (current_id >= max_id) {
                    max_id = current_id + 1;
                }
            }
        }

        if (max_id > max_allowed) {
            return 0;
        }
        return max_id;
    }

    void displayFullInventory() const {
        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "            MAMO CAFE - FULL INVENTORY LIST\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << left << setw(5) << "ID"
             << left << setw(40) << "Item Name"
             << right << setw(8) << "Price"
             << right << setw(8) << "Stock" << "\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        for (const auto& pair : inventory) {
            const Product& p = pair.second;
            cout << left << setw(5) << p.id
                 << left << setw(40) << p.name
                 << right << fixed << setprecision(2) << setw(8) << p.price
                 << right << setw(8) << p.stock << "\n";
        }
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
    }

    void displayMenuSection(const string& title, int min_id, int max_id) const {
        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << setw(55) << left << ("   " + title) << "\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << left << setw(5) << "ID"
             << left << setw(40) << "Item Name"
             << right << setw(8) << "Price" << "\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        for (const auto& pair : inventory) {
            const Product& p = pair.second;
            if (p.id >= min_id && p.id <= max_id) {
                if (p.stock > 0) {
                    cout << left << setw(5) << p.id
                         << left << setw(40) << p.name
                         << right << fixed << setprecision(2) << setw(8) << p.price << "\n";
                }
            }
        }
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
    }

    void addNewProduct() {
        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "             Select Category for New Item\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        int category_code = selectMenuCategory();

        if (category_code == 0) {
            cout << "New item creation cancelled.\n";
            return;
        }

        int category_base = 0;
        if (category_code == 1) category_base = 100;
        else if (category_code == 20) category_base = 200;
        else if (category_code == 30) category_base = 300;
        else if (category_code == 40) category_base = 400;
        else {
            cout << "Invalid category selection. New item creation cancelled.\n";
            return;
        }

        int new_id = getNextAvailableId(category_base);
        if (new_id == 0) {
            cout << "Error: The selected category is full. Cannot add new item.\n";
            return;
        }

        string name;
        double price;
        int stock;

        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "--- Introduce New Item to Menu (Assigned ID: " << new_id << ") ---\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        cout << "Enter New Item Name: ";
        getline(cin, name);

        cout << "Enter Item Price (e.g., 5.50): ";
        price = getDoubleInput();

        cout << "Enter Initial Supply Quantity: ";
        stock = getIntInput();


        if (category_base == 200 || category_base == 300 || category_base == 400) {
            cout << "Does this drink allow 'Hot' and 'Cold' choice? (1 for Yes, 0 for No): ";
            int is_hot_cold = getIntInput();
            if (is_hot_cold == 1) {
                name += " (Hot & Cold)";
                cout << "Note: Item name updated to indicate Hot & Cold options.\n";
            }
        }


        if (price <= 0 || stock < 0) {
            cout << "Error: Invalid price or stock quantity. Canceled.\n";
            return;
        }

        Product newProduct = {new_id, name, price, stock};
        inventory[new_id] = newProduct;
        cout << "Success! New item '" << name << "' (ID " << new_id << ") added to the menu.\n";
    }

    void adjustStock() {
        displayFullInventory();
        cout << "Enter Item ID to replenish/adjust supply (0 to cancel): ";
        int id = getIntInput();

        if (id == 0) return;

        auto it = inventory.find(id);
        if (it != inventory.end()) {
            cout << "Current Supply for " << it->second.name << ": " << it->second.stock << "\n";
            cout << "Enter new supply quantity (e.g., 50): ";
            int newStock = getIntInput();

            if (newStock < 0) {
                cout << "Error: Supply quantity cannot be negative.\n";
                return;
            }

            it->second.stock = newStock;
            cout << "Success! Supply for " << it->second.name << " updated to " << newStock << " units.\n";
        } else {
            cout << "Error: Item ID " << id << " not found.\n";
        }
    }

    void displayCompletedOrders() const {
        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "            MAMO CAFE - COMPLETED ORDERS\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        if (completed_orders.empty()) {
            cout << "No completed orders yet.\n";
            return;
        }

        for (const auto& order : completed_orders) {
            cout << "\n*** Customer ID: " << order.customerId << " | Total: $" << fixed << setprecision(2) << order.totalAmount << " ***\n";
            cout << left << setw(30) << "Item"
                 << right << setw(5) << "Qty"
                 << right << setw(10) << "Price" << "\n";
            cout << "----------------------------------------------\n";
            for (const auto& item : order.items) {
                cout << left << setw(30) << item.name.substr(0, 28)
                     << right << setw(5) << item.quantity
                     << right << fixed << setprecision(2) << setw(10) << item.price << "\n";
            }
            cout << "----------------------------------------------\n";
        }
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
    }

    void staffMenu() {
        int choice = -1;
        while (choice != 0) {
            cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "            MAMO CAFE - STAFF MANAGER\n";
            cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "1. View Entire Menu & Supplies\n";
            cout << "2. Replenish/Adjust Supply Stock\n";
            cout << "3. Introduce New Item to Menu\n";
            cout << "4. View Completed Orders (with Customer IDs)\n";
            cout << "0. Return to Main Portal\n";
            cout << "Enter your choice: ";
            choice = getIntInput();

            switch (choice) {
                case 1:
                    displayFullInventory();
                    break;
                case 2:
                    adjustStock();
                    break;
                case 3:
                    addNewProduct();
                    break;
                case 4:
                    displayCompletedOrders();
                    break;
                case 0:
                    cout << "Exiting Staff Manager...\n";
                    break;
                default:
                    cout << "Invalid option. Please try again.\n";
            }
        }
    }

    void authenticateStaff() {
        int entered_code;

        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "            STAFF ACCESS REQUIRED\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*++*+*+*+*+*+\n";
        cout << "Please enter the 6-digit Staff Code (0 to cancel): ";
        entered_code = getIntInput();

        if (entered_code == STAFF_CODE) {
            cout << "\nAccess Granted. Welcome, Staff Member.\n";
            staffMenu();
        } else if (entered_code != 0) {
            cout << "\nAccess Denied: Incorrect Staff Code.\n";
        } else {
            cout << "\nStaff login cancelled.\n";
        }
    }

    int selectMenuCategory() {
        int category_choice = -1;
        while (category_choice != 0) {
            cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "             SELECT ITEM CATEGORY\n";
            cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "1. Food (Sandwiches, Waffles, etc.)\n";
            cout << "2. Drinks\n";
            cout << "0. Go Back\n";
            cout << "Enter your choice: ";
            category_choice = getIntInput();

            if (category_choice == 1) return 1;

            if (category_choice == 2) {
                int drink_choice = -1;
                while (drink_choice != 0) {
                    cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
                    cout << "             SELECT DRINK TYPE\n";
                    cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*++*+*+*+*+\n";
                    cout << "1. Coffee (Hot & Cold)\n";
                    cout << "2. Cream Based (Hot & Cold)\n";
                    cout << "3. Tea (Hot & Cold)\n";
                    cout << "0. Go Back\n";
                    cout << "Enter your choice: ";
                    drink_choice = getIntInput();

                    if (drink_choice == 1) return 20;
                    if (drink_choice == 2) return 30;
                    if (drink_choice == 3) return 40;
                    if (drink_choice == 0) break;
                    cout << "Invalid drink choice. Please try again.\n";
                }
            } else if (category_choice == 0) {
                return 0;
            } else {
                cout << "Invalid category choice. Please try again.\n";
            }
        }
        return 0;
    }

    void placeOrderLogic(int category_code) {
        if (category_code == 0) return;

        int min_id = 0, max_id = 0;
        string title = "";

        if (category_code == 1) { title = "FOOD MENU"; min_id = 101; max_id = 199; }
        else if (category_code == 20) { title = "COFFEE SELECTIONS"; min_id = 201; max_id = 299; }
        else if (category_code == 30) { title = "CREAM BASED DRINKS"; min_id = 301; max_id = 399; }
        else if (category_code == 40) { title = "TEA SELECTIONS"; min_id = 401; max_id = 499; }

        displayMenuSection(title, min_id, max_id);

        cout << "Enter Item ID to add to your order (0 to cancel): ";
        int id = getIntInput();

        if (id == 0) return;

        if (id < min_id || id > max_id) {
            cout << "Error: The ID must be from the current menu section. Try again.\n";
            return;
        }

        auto it = inventory.find(id);
        if (it != inventory.end()) {
            const Product& p = it->second;
            cout << "Item: " << p.name << " (Available: " << p.stock << ")\n";
            if (p.stock <= 0) {
                cout << "Sorry, this item is currently out of stock.\n";
                return;
            }

            cout << "Enter quantity for your order: ";
            int quantity = getIntInput();

            if (quantity <= 0) {
                cout << "Error: Quantity must be greater than zero.\n";
                return;
            }

            if (quantity > p.stock) {
                cout << "Error: Not enough supply available. Maximum order: " << p.stock << "\n";
                return;
            }


            string final_name = p.name;
            string temperature_choice = "N/A";

            if (p.name.find("(Hot & Cold)") != string::npos) {
                int temp_choice = -1;
                while (temp_choice != 1 && temp_choice != 2) {
                    cout << "Select Temperature: 1. Hot | 2. Cold (0 to cancel item): ";
                    temp_choice = getIntInput();

                    if (temp_choice == 1) {
                        temperature_choice = "Hot";
                    } else if (temp_choice == 2) {
                        temperature_choice = "Cold";
                    } else if (temp_choice == 0) {
                        cout << "Item addition cancelled.\n";
                        return;
                    } else {
                        cout << "Invalid temperature choice.\n";
                    }
                }


                size_t pos = final_name.find("(Hot & Cold)");
                if (pos != string::npos) {
                    final_name.replace(pos, 12, "(" + temperature_choice + ")");
                }
            }


            bool foundInCart = false;

            for (auto& item : customer_cart) {
                if (item.productId == id && item.temperature == temperature_choice) {
                    item.quantity += quantity;
                    foundInCart = true;
                    break;
                }
            }

            if (!foundInCart) {

                customer_cart.push_back({id, final_name, p.price, quantity, temperature_choice});
            }

            cout << "Order placed: " << quantity << " x " << final_name << " added to your order list.\n";
        } else {
            cout << "Error: Item ID " << id << " not found on the menu.\n";
        }
    }

    void modifyCart() {
        if (customer_cart.empty()) {
            cout << "\nYour order list is empty. Nothing to modify.\n";
            return;
        }

        viewCart();
        cout << "\nEnter the Item ID from your order list to modify (0 to cancel): ";
        int id_to_modify = getIntInput();

        if (id_to_modify == 0) return;


        vector<CartItem*> potential_matches;

        for (auto& item : customer_cart) {
            if (item.productId == id_to_modify) {
                potential_matches.push_back(&item);
            }
        }

        CartItem* cart_item_ptr = nullptr;

        if (potential_matches.empty()) {
            cout << "Error: Item ID " << id_to_modify << " is not in your current order.\n";
            return;
        } else if (potential_matches.size() == 1) {
            cart_item_ptr = potential_matches[0];
        } else {

            cout << "\nMultiple matching items found (different temperatures):\n";
            for (size_t i = 0; i < potential_matches.size(); ++i) {
                cout << "  " << i + 1 << ". " << potential_matches[i]->name << " (Qty: " << potential_matches[i]->quantity << ")\n";
            }
            cout << "Enter the number corresponding to the item you wish to modify: ";
            int selection = getIntInput();

            if (selection > 0 && selection <= potential_matches.size()) {
                cart_item_ptr = potential_matches[selection - 1];
            } else {
                cout << "Invalid selection. Modification cancelled.\n";
                return;
            }
        }


        cout << "\nModifying order: " << cart_item_ptr->name << " (Current Qty: " << cart_item_ptr->quantity << ")\n";
        cout << "1. Change Quantity\n";
        cout << "2. Remove Item from Order\n";
        cout << "Enter choice: ";
        int modify_choice = getIntInput();

        if (modify_choice == 1) {
            cout << "Enter new quantity (0 to remove): ";
            int new_qty = getIntInput();

            if (new_qty < 0) {
                cout << "Error: Quantity cannot be negative.\n";
                return;
            }

            auto inv_it = inventory.find(cart_item_ptr->productId);

            int available_stock = inv_it->second.stock + cart_item_ptr->quantity;

            if (new_qty > available_stock) {
                cout << "Error: New quantity exceeds available supply (" << available_stock << ").\n";
                return;
            }

            if (new_qty == 0) {

                for (auto it = customer_cart.begin(); it != customer_cart.end(); ) {
                    if (&(*it) == cart_item_ptr) {
                        it = customer_cart.erase(it);
                    } else {
                        ++it;
                    }
                }

                cout << "Item removed from order list.\n";
            } else {
                cart_item_ptr->quantity = new_qty;
                cout << "Quantity updated to " << new_qty << ".\n";
            }
        } else if (modify_choice == 2) {

            for (auto it = customer_cart.begin(); it != customer_cart.end(); ) {
                if (&(*it) == cart_item_ptr) {
                    it = customer_cart.erase(it);
                } else {
                    ++it;
                }
            }
            cout << "Item removed from order list.\n";
        } else {
            cout << "Invalid choice. Returning to menu.\n";
        }
    }

    void viewCart() const {
        if (customer_cart.empty()) {
            cout << "\nYour order list is empty.\n";
            return;
        }

        double subtotal = 0.0;
        cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
        cout << "                YOUR CURRENT ORDER LIST\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        cout << left << setw(5) << "ID"
             << left << setw(30) << "Item"
             << right << setw(10) << "Price"
             << right << setw(5) << "Qty"
             << right << setw(10) << "Total" << "\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        for (const auto& item : customer_cart) {
            double itemTotal = item.price * item.quantity;
            subtotal += itemTotal;

            cout << left << setw(5) << item.productId
                 << left << setw(30) << item.name.substr(0, 28)
                 << right << fixed << setprecision(2) << setw(10) << item.price
                 << right << setw(5) << item.quantity
                 << right << setw(10) << itemTotal << "\n";
        }
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

        cout << left << setw(45) << "Subtotal:"
             << right << setw(10) << subtotal << "\n";
        cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*++*+*+*+*+*+*+*+*+*\n";
    }

    void checkout() {
        if (customer_cart.empty()) {
            cout << "Cannot checkout: Your order list is empty.\n";
            return;
        }

        viewCart();
        cout << "\nReady to confirm and start the brew? (1 for Yes, 0 for No): ";
        int confirm = getIntInput();

        if (confirm == 1) {
            double finalTotal = 0.0;
            bool critical_error = false;

            for (const auto& item : customer_cart) {
                auto it = inventory.find(item.productId);
                if (it != inventory.end()) {
                    if (it->second.stock >= item.quantity) {
                        it->second.stock -= item.quantity;
                        finalTotal += item.price * item.quantity;
                    } else {
                        cout << "CRITICAL ERROR: Supply insufficient for " << item.name << ". Order failed.\n";
                        critical_error = true;
                        break;
                    }
                }
            }

            if (critical_error) {
                customer_cart.clear();
                return;
            }

            Order new_order;
            new_order.customerId = next_customer_id;
            new_order.items = customer_cart;
            new_order.totalAmount = finalTotal;

            completed_orders.push_back(new_order);
            next_customer_id++;

            cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "          ORDER CONFIRMED! BREWING IN PROGRESS!\n";
            cout << "          Your Customer ID is: " << new_order.customerId << "\n";
            cout << "          Total Charge: $" << fixed << setprecision(2) << finalTotal << "\n";
            cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";

            customer_cart.clear();
        } else {
            cout << "Order cancelled. Items remain in your order list.\n";
        }
    }

    void customerMenu() {
        int choice = -1;
        customer_cart.clear();

        while (choice != 0) {
            cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "            MAMO CAFE - ORDER DESK\n";
            cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+\n";
            cout << "1. Browse Menu (View Available Items)\n";
            cout << "2. Place New Order Item\n";
            cout << "3. View Current Order List\n";
            cout << "4. Modify/Remove Item from Order\n";
            cout << "5. Check Out & Brew (Finalize Purchase)\n";
            cout << "0. Return to Main Portal\n";
            cout << "Enter your choice: ";
            choice = getIntInput();

            int category_code;

            switch (choice) {
                case 1:
                    category_code = selectMenuCategory();
                    if (category_code == 1) displayMenuSection("FOOD MENU", 101, 199);
                    else if (category_code == 20) displayMenuSection("COFFEE SELECTIONS", 201, 299);
                    else if (category_code == 30) displayMenuSection("CREAM BASED DRINKS", 301, 399);
                    else if (category_code == 40) displayMenuSection("TEA SELECTIONS", 401, 499);
                    break;
                case 2:
                    category_code = selectMenuCategory();
                    placeOrderLogic(category_code);
                    break;
                case 3:
                    viewCart();
                    break;
                case 4:
                    modifyCart();
                    break;
                case 5:
                    checkout();
                    break;
                case 0:
                    cout << "Exiting Order Desk. Your current order has been cleared.\n";
                    customer_cart.clear();
                    break;
                default:
                    cout << "Invalid option. Please try again.\n";
            }
        }
    }

public:
    RetailSystem() {
        initializeInventory();
    }

    void start() {
        int role_choice = -1;
        while (role_choice != 0) {
            cout << "\n*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*\n";
            cout << "      MAMO CAFE PORTAL\n";
            cout << "*+*+*+*+*+*+*+*+*+*+*+*+*+*+*+*\n";
            cout << "Please select your role:\n";
            cout << "1. Cafe Staff (Manage Inventory & Menu)\n";
            cout << "2. Customer (Browse Menu & Place Orders)\n";
            cout << "0. Exit Cafe System\n";
            cout << "Enter your choice: ";

            role_choice = getIntInput();

            switch (role_choice) {
                case 1:
                    authenticateStaff();
                    break;
                case 2:
                    customerMenu();
                    break;
                case 0:
                    cout << "\nThank you for using the Mamo Cafe System. Have a great day!\n";
                    break;
                default:
                    cout << "Invalid choice. Please enter 1, 2, or 0.\n";
            }
        }
    }
};

int main() {
    cout << fixed << setprecision(2);
    RetailSystem app;
    app.start();

    return 0;
}
