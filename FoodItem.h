// FoodItem.h
// This file contains the FoodItem class.
// One FoodItem object = one dish on our restaurant menu.
// Phase 3: Data is now PRIVATE (Encapsulation).

#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class FoodItem {
private:
    // ----- Private data members -----
    // These can ONLY be used inside this class.
    int id;
    string name;
    double price;

public:
    // ----- Constructor -----
    FoodItem(int itemId, string itemName, double itemPrice) {
        id = itemId;
        name = itemName;
        price = 0.0;            // Start with a safe value
        setPrice(itemPrice);    // Use the setter, so the price is checked
    }

    // ----- Getters (read-only access) -----
    // 'const' means: this function only READS data, it never changes it.
    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    double getPrice() const {
        return price;
    }

    // ----- Setter (controlled change) -----
    // Returns true if the price was changed, false if it was rejected.
    bool setPrice(double newPrice) {
        if (newPrice <= 0) {
            cout << "Error: Price must be greater than 0. Price not changed." << endl;
            return false;
        }
        price = newPrice;
        return true;
    }

    // ----- Display one row of the menu -----
    void display() const {
        cout << left << setw(5) << id
             << setw(25) << name
             << right << setw(10) << fixed << setprecision(2) << price
             << endl;
    }
};

#endif