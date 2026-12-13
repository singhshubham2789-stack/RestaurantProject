// Customer.h
// A customer has a name, a phone number and an Order.
// COMPOSITION: Customer "has an" Order.

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include "Order.h"
using namespace std;

class Customer {
private:
    string name;
    string phone;
    Order order;    // Composition: an Order object inside Customer

public:
    Customer(const string& customerName, const string& customerPhone) {
        name = customerName;
        phone = customerPhone;
    }

    string getName() const {
        return name;
    }

    string getPhone() const {
        return phone;
    }

    // Version for changing the order (add / modify / remove)
    Order& getOrder() {
        return order;
    }

    // Read-only version (used by Bill). Same name, but 'const'.
    const Order& getOrder() const {
        return order;
    }
};

#endif