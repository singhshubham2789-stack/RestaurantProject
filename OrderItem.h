// OrderItem.h
// One line of a customer's order, e.g. "2 x Veg Burger".
// Phase 6: added operator overloading (+, +=, <<).

#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <iostream>
#include <iomanip>
#include "FoodItem.h"
using namespace std;

class OrderItem {
private:
    FoodItem food;
    int quantity;

public:
    OrderItem(const FoodItem& item, int qty) : food(item) {
        quantity = 1;
        setQuantity(qty);
    }

    const FoodItem& getFood() const {
        return food;
    }

    int getQuantity() const {
        return quantity;
    }

    double getItemTotal() const {
        return food.getPrice() * quantity;
    }

    bool setQuantity(int newQuantity) {
        if (newQuantity <= 0) {
            cout << "Error: Quantity must be at least 1." << endl;
            return false;
        }
        quantity = newQuantity;
        return true;
    }

    // ----- OPERATOR OVERLOADING -----

    // 1) OrderItem + OrderItem  ->  total price of both (a double)
    //    Example: double t = item1 + item2;
    double operator+(const OrderItem& other) const {
        return getItemTotal() + other.getItemTotal();
    }

    // 2) cout << orderItem
    //    "friend" lets this outside function use our class.
    friend ostream& operator<<(ostream& out, const OrderItem& item);
};

// 3) double += OrderItem   (adds an item's total to a running total)
//    Not inside the class, because the LEFT side is a double, not an OrderItem.
inline double& operator+=(double& total, const OrderItem& item) {
    total = total + item.getItemTotal();
    return total;
}

// Definition of cout << orderItem
inline ostream& operator<<(ostream& out, const OrderItem& item) {
    out << left << setw(25) << item.food.getName()
        << right << setw(5) << item.quantity
        << setw(10) << fixed << setprecision(2) << item.food.getPrice()
        << setw(12) << item.getItemTotal();
    return out;   // returning 'out' allows chaining: cout << a << b
}

#endif