// Menu.h
// Menu holds POINTERS to FoodItem objects (polymorphism).
// Has a destructor, overloaded searchItem(), add/update/delete.

#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include "FoodItem.h"
#include "Exceptions.h"
using namespace std;

class Menu {
private:
    vector<FoodItem*> items;

    int findIndex(int id) const {
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i]->getId() == id) {
                return (int)i;
            }
        }
        return -1;
    }

    static string toLower(string s) {
        transform(s.begin(), s.end(), s.begin(),
                  [](unsigned char c) { return tolower(c); });
        return s;
    }

public:
    Menu() {}

    // DESTRUCTOR: frees every object created with 'new'
    ~Menu() {
        for (size_t i = 0; i < items.size(); i++) {
            delete items[i];
        }
    }

    // Menu owns raw pointers, so copying is not allowed
    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    // ADD (throws RestaurantException on bad data)
    void addItem(const string& category, int id, const string& name, double price) {
        if (price <= 0) throw RestaurantException("Price must be greater than 0.");
        if (name.empty()) throw RestaurantException("Name cannot be empty.");
        if (findIndex(id) != -1) throw RestaurantException("An item with this ID already exists.");

        FoodItem* item = nullptr;
        if (category == "Starter")          item = new Starter(id, name, price);
        else if (category == "Main Course") item = new MainCourse(id, name, price);
        else if (category == "Dessert")     item = new Dessert(id, name, price);
        else if (category == "Beverage")    item = new Beverage(id, name, price);
        else throw RestaurantException("Unknown category: " + category);

        items.push_back(item);
    }

    // UPDATE
    void updatePrice(int id, double newPrice) {
        int pos = findIndex(id);
        if (pos == -1) throw RestaurantException("Item not found.");
        if (newPrice <= 0) throw RestaurantException("Price must be greater than 0.");
        items[pos]->setPrice(newPrice);
    }

    // DELETE
    void removeItem(int id) {
        int pos = findIndex(id);
        if (pos == -1) throw RestaurantException("Item not found.");
        delete items[pos];
        items.erase(items.begin() + pos);
    }

    // SEARCH: FUNCTION OVERLOADING (same name, different parameters)
    const FoodItem* searchItem(int id) const {
        int pos = findIndex(id);
        return (pos == -1) ? nullptr : items[pos];
    }

    const FoodItem* searchItem(const string& name) const {
        string key = toLower(name);
        for (size_t i = 0; i < items.size(); i++) {
            if (toLower(items[i]->getName()).find(key) != string::npos) {
                return items[i];
            }
        }
        return nullptr;
    }

    int nextId() const {
        int maxId = 0;
        for (size_t i = 0; i < items.size(); i++) {
            if (items[i]->getId() > maxId) maxId = items[i]->getId();
        }
        return maxId + 1;
    }

    int getSize() const { return (int)items.size(); }
    bool isEmpty() const { return items.empty(); }
    bool hasItem(int id) const { return findIndex(id) != -1; }

    const FoodItem& getItem(int id) const {
        int pos = findIndex(id);
        if (pos == -1) throw RestaurantException("Item not found.");
        return *items[pos];
    }

    const FoodItem& at(size_t index) const { return *items[index]; }

    void loadDefaults() {
        addItem("Main Course", 1, "Margherita Pizza", 249.00);
        addItem("Main Course", 2, "Veg Burger", 129.00);
        addItem("Starter",     3, "Paneer Tikka", 219.00);
        addItem("Main Course", 4, "Masala Dosa", 99.00);
        addItem("Main Course", 5, "Veg Biryani", 179.00);
        addItem("Main Course", 6, "Butter Naan", 45.00);
        addItem("Beverage",    7, "Cold Coffee", 89.00);
        addItem("Dessert",     8, "Gulab Jamun", 59.00);
    }

    // POLYMORPHISM: items[i] is a base pointer, derived display runs
    void display() const {
        cout << endl;
        cout << "                    FOOD MENU" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << left << setw(5) << "ID"
             << setw(25) << "Item Name"
             << setw(14) << "Category"
             << right << setw(10) << "Price (Rs)" << endl;
        cout << "------------------------------------------------------" << endl;
        for (size_t i = 0; i < items.size(); i++) {
            items[i]->display();
        }
        cout << "------------------------------------------------------" << endl;
    }
};

#endif
