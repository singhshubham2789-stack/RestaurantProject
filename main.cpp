// main.cpp
// Restaurant Management System - Phase 9
// Purpose: Order, modify, bill with GST, and save/read bills from a file

#include <iostream>
#include <limits>
#include <string>
#include <cctype>
#include "Menu.h"
#include "Customer.h"
#include "Bill.h"
#include "FileManager.h"
using namespace std;

const int MAX_QUANTITY = 20;
const string ORDERS_FILE = "data/orders.txt";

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

string readName() {
    string name;
    while (true) {
        cout << "Enter customer name: ";
        getline(cin, name);
        if (!name.empty()) {
            return name;
        }
        cout << "Name cannot be empty!" << endl;
    }
}

string readPhone() {
    string phone;
    while (true) {
        cout << "Enter 10-digit phone number: ";
        getline(cin, phone);

        bool valid = (phone.length() == 10);
        for (size_t i = 0; i < phone.length(); i++) {
            if (!isdigit(phone[i])) {
                valid = false;
            }
        }

        if (valid) {
            return phone;
        }
        cout << "Invalid phone number! Enter exactly 10 digits." << endl;
    }
}

void placeOrder(const Menu& menu, Order& order) {
    menu.display();
    cout << "Enter item ID and quantity. Enter 0 as ID to finish." << endl;

    while (true) {
        int id = readInt("\nItem ID (0 to finish): ");

        if (id == 0) {
            break;
        }
        if (!menu.hasItem(id)) {
            cout << "Invalid ID! Please choose between 1 and " << menu.getSize() << "." << endl;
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
    if (id == 0) {
        return;
    }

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
    if (id == 0) {
        return;
    }

    if (order.removeItem(id)) {
        cout << "Item removed successfully!" << endl;
    }
}

// Shows the bill on screen and saves it to the file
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

int main() {
    cout << "==============================================" << endl;
    cout << "     WELCOME TO RESTAURANT MANAGEMENT SYSTEM" << endl;
    cout << "==============================================" << endl;

    Menu menu;
    FileManager fileManager(ORDERS_FILE);

    string name = readName();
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
        cout << "8. Exit" << endl;
        cout << "===============================" << endl;
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                menu.display();
                break;
            case 2:
                placeOrder(menu, customer.getOrder());
                break;
            case 3:
                cout << endl << "Customer: " << customer.getName()
                     << " (" << customer.getPhone() << ")" << endl;
                customer.getOrder().display();
                break;
            case 4:
                modifyOrder(customer.getOrder());
                break;
            case 5:
                removeFromOrder(customer.getOrder());
                break;
            case 6:
                generateBill(customer, fileManager);
                break;
            case 7:
                cout << endl << "========== SAVED ORDERS ==========" << endl;
                fileManager.showSavedBills();
                break;
            case 8:
                cout << "Thank you for visiting, " << customer.getName() << "! Goodbye." << endl;
                break;
            default:
                cout << "Invalid choice! Please enter 1 to 8." << endl;
        }
    } while (choice != 8);

    return 0;
}