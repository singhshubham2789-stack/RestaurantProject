// // Order.h
// The customer's complete order = a list of OrderItem objects.
// Phase 9: displayItems() can now print to the screen OR a file.

#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <iomanip>
#include <vector>
#include "OrderItem.h"
using namespace std;

class Order {
private:
    vector<OrderItem> items;

    int findItem(int foodId) const {
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i].getFood().getId() == foodId) {
                return (int)i;
            }
        }
        return -1;
    }

public:
    void addItem(const FoodItem& food, int quantity) {
        if (quantity <= 0) {
            cout << "Error: Quantity must be at least 1." << endl;
            return;
        }

        int pos = findItem(food.getId());
        if (pos != -1) {
            items[pos].setQuantity(items[pos].getQuantity() + quantity);
            return;
        }

        items.push_back(OrderItem(food, quantity));
    }

    bool modifyQuantity(int foodId, int newQuantity) {
        int pos = findItem(foodId);
        if (pos == -1) {
            cout << "Error: That item is not in your order." << endl;
            return false;
        }
        return items[pos].setQuantity(newQuantity);
    }

    bool removeItem(int foodId) {
        int pos = findItem(foodId);
        if (pos == -1) {
            cout << "Error: That item is not in your order." << endl;
            return false;
        }
        items.erase(items.begin() + pos);
        return true;
    }

    bool isEmpty() const {
        return items.empty();
    }

    int getItemCount() const {
        return (int)items.size();
    }

    double getSubtotal() const {
        double total = 0;
        for (size_t i = 0; i < items.size(); i++) {
            total += items[i];     // double += OrderItem
        }
        return total;
    }

    // Order table with ID column (used while editing the order)
    void display() const {
        if (items.empty()) {
            cout << "Your order is empty." << endl;
            return;
        }

        cout << "---------------------------------------------------------------" << endl;
        cout << left << setw(5) << "ID"
             << setw(25) << "Item Name"
             << right << setw(5) << "Qty"
             << setw(10) << "Price"
             << setw(12) << "Total" << endl;
        cout << "---------------------------------------------------------------" << endl;

        for (size_t i = 0; i < items.size(); i++) {
            cout << left << setw(5) << items[i].getFood().getId()
                 << items[i] << endl;
        }

        cout << "---------------------------------------------------------------" << endl;
        cout << left << setw(45) << "Subtotal"
             << right << setw(12) << fixed << setprecision(2) << getSubtotal() << endl;
    }

    // Item rows only. 'out' can be cout (screen) or an ofstream (file).
    void displayItems(ostream& out) const {
        for (size_t i = 0; i < items.size(); i++) {
            out << items[i] << endl;
        }
    }
};

#endif