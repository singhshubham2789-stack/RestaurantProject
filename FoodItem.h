// FoodItem.h
// FoodItem is an ABSTRACT base class.
// Starter, MainCourse, Dessert, Beverage INHERIT from it.

#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class FoodItem {
private:
    int id;
    string name;
    double price;

public:
    FoodItem(int itemId, string itemName, double itemPrice) {
        id = itemId;
        name = itemName;
        price = 0.0;
        setPrice(itemPrice);
    }

    // Virtual destructor: delete on a base pointer also runs derived destructor
    virtual ~FoodItem() {}

    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }

    bool setPrice(double newPrice) {
        if (newPrice <= 0) {
            cout << "Error: Price must be greater than 0. Price not changed." << endl;
            return false;
        }
        price = newPrice;
        return true;
    }

    // PURE VIRTUAL = ABSTRACTION (FoodItem objects cannot be created directly)
    virtual string getCategory() const = 0;

    // VIRTUAL = POLYMORPHISM (correct getCategory() is chosen at run time)
    virtual void display() const {
        cout << left << setw(5) << id
             << setw(25) << name
             << setw(14) << getCategory()
             << right << setw(10) << fixed << setprecision(2) << price
             << endl;
    }
};

// ----- Derived classes (INHERITANCE) -----
class Starter : public FoodItem {
public:
    Starter(int id, string name, double price) : FoodItem(id, name, price) {}
    string getCategory() const override { return "Starter"; }
};

class MainCourse : public FoodItem {
public:
    MainCourse(int id, string name, double price) : FoodItem(id, name, price) {}
    string getCategory() const override { return "Main Course"; }
};

class Dessert : public FoodItem {
public:
    Dessert(int id, string name, double price) : FoodItem(id, name, price) {}
    string getCategory() const override { return "Dessert"; }
};

class Beverage : public FoodItem {
public:
    Beverage(int id, string name, double price) : FoodItem(id, name, price) {}
    string getCategory() const override { return "Beverage"; }
};

#endif