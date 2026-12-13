// main.cpp - Restaurant Management System (final version)

#include <iostream>
#include <limits>
#include <string>
#include <cctype>
#include "Menu.h"
#include "Customer.h"
#include "Bill.h"
#include "FileManager.h"
#include "Exceptions.h"
using namespace std;

const int MAX_QUANTITY = 20;
const string ORDERS_FILE = "data/orders.txt";
const string MENU_FILE = "data/menu.txt";

int readInt(const string& message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a number." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& message) {
    double value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a number." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& message) {
    string text;
    while (true) {
        cout << message;
        getline(cin, text);
        if (!text.empty()) return text;
        cout << "This cannot be empty!" << endl;
    }
}

string readPhone() {
    string phone;
    while (true) {
        cout << "Enter 10-digit phone number: ";
        getline(cin, phone);
        bool valid = (phone.length() == 10);
        for (size_t i = 0; i < phone.length(); i++) {
            if (!isdigit(phone[i])) valid = false;
        }
        if (valid) return phone;
        cout << "Invalid phone number! Enter exactly 10 digits." << endl;
    }
}

void placeOrder(const Menu& menu, Order& order) {
    menu.display();
    cout << "Enter item ID and quantity. Enter 0 as ID to finish." << endl;

    while (true) {
        int id = readInt("\nItem ID (0 to finish): ");
        if (id == 0) break;

        if (!menu.hasItem(id)) {
            cout << "Invalid ID! Please choose an ID from the menu." << endl;
            continue;
        }

        int qty = readInt("Quantity (1-" + to_string(MAX_QUANTITY) + "): ");
        if (qty < 1 || qty > MAX_QUANTITY) {
            cout << "Invalid quantity! Allowed range is 1 to " << MAX_QUANTITY << "." << endl;
            continue;
        }

        order.addItem(menu.getItem(id), qty);
        cout << "Added: " << qty << " x " << menu.getItem(id).getName() << endl;
    }
}

void modifyOrder(Order& order) {
    if (order.isEmpty()) {
        cout << "Your order is empty. Nothing to modify." << endl;
        return;
    }
    cout << endl << "          YOUR CURRENT ORDER" << endl;
    order.display();

    int id = readInt("\nEnter the ID of the item to modify (0 to cancel): ");
    if (id == 0) return;

    int qty = readInt("Enter new quantity (1-" + to_string(MAX_QUANTITY) + "): ");
    if (qty < 1 || qty > MAX_QUANTITY) {
        cout << "Invalid quantity! Allowed range is 1 to " << MAX_QUANTITY << "." << endl;
        return;
    }
    if (order.modifyQuantity(id, qty)) {
        cout << "Quantity updated successfully!" << endl;
    }
}

void removeFromOrder(Order& order) {
    if (order.isEmpty()) {
        cout << "Your order is empty. Nothing to remove." << endl;
        return;
    }
    cout << endl << "          YOUR CURRENT ORDER" << endl;
    order.display();

    int id = readInt("\nEnter the ID of the item to remove (0 to cancel): ");
    if (id == 0) return;

    if (order.removeItem(id)) {
        cout << "Item removed successfully!" << endl;
    }
}

void generateBill(const Customer& customer, const FileManager& fileManager) {
    if (customer.getOrder().isEmpty()) {
        cout << "Your order is empty. Please place an order first." << endl;
        return;
    }
    Bill bill(customer);
    bill.display();
    if (fileManager.saveBill(bill)) {
        cout << "Bill saved to " << ORDERS_FILE << endl;
    }
}

// ---------- ADMIN PANEL: Add / Update / Delete / Search ----------
void adminPanel(Menu& menu, const FileManager& fileManager) {
    int choice;
    do {
        cout << endl << "========== ADMIN PANEL ==========" << endl;
        cout << "1. Add Menu Item" << endl;
        cout << "2. Update Item Price" << endl;
        cout << "3. Delete Menu Item" << endl;
        cout << "4. Search Item" << endl;
        cout << "5. View Menu" << endl;
        cout << "6. Back" << endl;
        cout << "=================================" << endl;
        choice = readInt("Enter your choice: ");

        try {   // EXCEPTION HANDLING
            switch (choice) {
                case 1: {
                    cout << "Category: 1.Starter 2.Main Course 3.Dessert 4.Beverage" << endl;
                    int c = readInt("Choose category (1-4): ");
                    string categories[] = {"Starter", "Main Course", "Dessert", "Beverage"};
                    if (c < 1 || c > 4) throw RestaurantException("Invalid category choice.");
                    string name = readLine("Item name: ");
                    double price = readDouble("Price (Rs): ");
                    int id = menu.nextId();
                    menu.addItem(categories[c - 1], id, name, price);
                    fileManager.saveMenu(menu);
                    cout << "Item added with ID " << id << "." << endl;
                    break;
                }
                case 2: {
                    int id = readInt("Item ID to update: ");
                    double price = readDouble("New price (Rs): ");
                    menu.updatePrice(id, price);
                    fileManager.saveMenu(menu);
                    cout << "Price updated." << endl;
                    break;
                }
                case 3: {
                    int id = readInt("Item ID to delete: ");
                    menu.removeItem(id);
                    fileManager.saveMenu(menu);
                    cout << "Item deleted." << endl;
                    break;
                }
                case 4: {
                    cout << "Search by 1.ID  2.Name" << endl;
                    int how = readInt("Choose (1-2): ");
                    const FoodItem* found = nullptr;
                    if (how == 1) {
                        found = menu.searchItem(readInt("Enter ID: "));      // overload 1
                    } else if (how == 2) {
                        found = menu.searchItem(readLine("Enter name: "));   // overload 2
                    } else {
                        throw RestaurantException("Invalid search option.");
                    }
                    if (found == nullptr) throw RestaurantException("No matching item found.");
                    found->display();
                    break;
                }
                case 5:
                    menu.display();
                    break;
                case 6:
                    break;
                default:
                    cout << "Invalid choice! Please enter 1 to 6." << endl;
            }
        } catch (const RestaurantException& e) {
            cout << "Error: " << e.what() << endl;
        }
    } while (choice != 6);
}

int main() {
    cout << "==============================================" << endl;
    cout << "     WELCOME TO RESTAURANT MANAGEMENT SYSTEM" << endl;
    cout << "==============================================" << endl;

    Menu menu;
    FileManager fileManager(ORDERS_FILE, MENU_FILE);

    // Load menu from file. If the file is missing/empty, use defaults.
    if (!fileManager.loadMenu(menu)) {
        menu.loadDefaults();
        fileManager.saveMenu(menu);
    }

    string name = readLine("Enter customer name: ");
    string phone = readPhone();
    Customer customer(name, phone);

    cout << endl << "Hello, " << customer.getName() << "! Welcome." << endl;

    int choice;
    do {
        cout << endl;
        cout << "========== MAIN MENU ==========" << endl;
        cout << "1. View Menu" << endl;
        cout << "2. Place Order" << endl;
        cout << "3. View Current Order" << endl;
        cout << "4. Modify Order" << endl;
        cout << "5. Remove Item" << endl;
        cout << "6. Generate Final Bill" << endl;
        cout << "7. View Saved Orders" << endl;
        cout << "8. Admin Panel" << endl;
        cout << "9. Exit" << endl;
        cout << "===============================" << endl;
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: menu.display(); break;
            case 2: placeOrder(menu, customer.getOrder()); break;
            case 3:
                cout << endl << "Customer: " << customer.getName()
                     << " (" << customer.getPhone() << ")" << endl;
                customer.getOrder().display();
                break;
            case 4: modifyOrder(customer.getOrder()); break;
            case 5: removeFromOrder(customer.getOrder()); break;
            case 6: generateBill(customer, fileManager); break;
            case 7:
                cout << endl << "========== SAVED ORDERS ==========" << endl;
                fileManager.showSavedBills();
                break;
            case 8: adminPanel(menu, fileManager); break;
            case 9:
                cout << "Thank you for visiting, " << customer.getName() << "! Goodbye." << endl;
                break;
            default:
                cout << "Invalid choice! Please enter 1 to 9." << endl;
        }
    } while (choice != 9);

    return 0;
}