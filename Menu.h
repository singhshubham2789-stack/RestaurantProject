// Menu.h
// The restaurant's menu = a list of FoodItem objects.
// COMPOSITION: Menu "has many" FoodItems.

#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <iomanip>
#include <vector>
#include "FoodItem.h"
using namespace std;

class Menu {
private:
    vector<FoodItem> items;   // The menu is made of FoodItem objects

public:
    // Constructor: fills the menu when a Menu object is created
    Menu() {
        items.push_back(FoodItem(1, "Margherita Pizza", 249.00));
        items.push_back(FoodItem(2, "Veg Burger",       129.00));
        items.push_back(FoodItem(3, "Paneer Tikka",     219.00));
        items.push_back(FoodItem(4, "Masala Dosa",       99.00));
        items.push_back(FoodItem(5, "Veg Biryani",      179.00));
        items.push_back(FoodItem(6, "Butter Naan",       45.00));
        items.push_back(FoodItem(7, "Cold Coffee",       89.00));
        items.push_back(FoodItem(8, "Gulab Jamun",       59.00));
    }

    // How many items are on the menu?
    int getSize() const {
        return (int)items.size();
    }

    // Is this ID valid? (IDs run from 1 to size)
    bool hasItem(int id) const {
        return id >= 1 && id <= getSize();
    }

    // Get the FoodItem with this ID. Call hasItem() first!
    const FoodItem& getItem(int id) const {
        return items[id - 1];   // ID 1 is at position 0
    }

    // Print the whole menu
    void display() const {
        cout << endl;
        cout << "               FOOD MENU" << endl;
        cout << "----------------------------------------" << endl;
        cout << left << setw(5) << "ID"
             << setw(25) << "Item Name"
             << right << setw(10) << "Price (Rs)" << endl;
        cout << "----------------------------------------" << endl;
        for (size_t i = 0; i < items.size(); i++) {
            items[i].display();
        }
        cout << "----------------------------------------" << endl;
    }
};

#endif