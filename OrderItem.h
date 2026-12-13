// OrderItem.h
// One line of an order. Keeps a snapshot of the dish (id, name, price).
// Operator overloading: +, +=, <<

#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <iostream>
#include <iomanip>
#include <string>
#include "FoodItem.h"
using namespace std;

class OrderItem {
private:
    int foodId;
    string foodName;
    double unitPrice;
    int quantity;

public:
    OrderItem(const FoodItem& item, int qty) {
        foodId = item.getId();
        foodName = item.getName();
        unitPrice = item.getPrice();
        quantity = 1;
        setQuantity(qty);
    }

    int getFoodId() const { return foodId; }
    string getFoodName() const { return foodName; }
    double getUnitPrice() const { return unitPrice; }
    int getQuantity() const { return quantity; }

    double getItemTotal() const {
        return unitPrice * quantity;
    }

    bool setQuantity(int newQuantity) {
        if (newQuantity <= 0) {
            cout << "Error: Quantity must be at least 1." << endl;
            return false;
        }
        quantity = newQuantity;
        return true;
    }

    // OrderItem + OrderItem -> combined total
    double operator+(const OrderItem& other) const {
        return getItemTotal() + other.getItemTotal();
    }

    friend ostream& operator<<(ostream& out, const OrderItem& item);
};

// double += OrderItem
inline double& operator+=(double& total, const OrderItem& item) {
    total = total + item.getItemTotal();
    return total;
}

inline ostream& operator<<(ostream& out, const OrderItem& item) {
    out << left << setw(25) << item.foodName
        << right << setw(5) << item.quantity
        << setw(10) << fixed << setprecision(2) << item.unitPrice
        << setw(12) << item.getItemTotal();
    return out;
}

#endif