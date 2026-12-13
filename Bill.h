// Bill.h
// Creates the final bill with GST for a customer's order.
// Phase 9: print() works for the screen AND for files.
// COMPOSITION: Bill uses a Customer (and through it, the Order).
// ENCAPSULATION: the GST rates are private constants.

#ifndef BILL_H
#define BILL_H

#include <iostream>
#include <iomanip>
#include <cmath>       // For round()
#include "Customer.h"
using namespace std;

class Bill {
private:
    const Customer& customer;

    // GST for restaurant food: 2.5% CGST + 2.5% SGST = 5%
    static constexpr double CGST_RATE = 2.5;
    static constexpr double SGST_RATE = 2.5;

    // Round to 2 decimals (paise) so lines add up exactly
    static double roundToPaise(double amount) {
        return round(amount * 100.0) / 100.0;
    }

public:
    Bill(const Customer& c) : customer(c) {}

    double getSubtotal() const {
        return customer.getOrder().getSubtotal();
    }

    double getCGST() const {
        return roundToPaise(getSubtotal() * CGST_RATE / 100.0);
    }

    double getSGST() const {
        return roundToPaise(getSubtotal() * SGST_RATE / 100.0);
    }

    double getTotalGST() const {
        return getCGST() + getSGST();
    }

    double getGrandTotal() const {
        return getSubtotal() + getTotalGST();
    }

    // Prints the bill to ANY output stream (cout or a file)
    void print(ostream& out) const {
        const string line = "---------------------------------------------------------";

        out << endl;
        out << "=========================================================" << endl;
        out << "              RESTAURANT MANAGEMENT SYSTEM" << endl;
        out << "                      FINAL BILL" << endl;
        out << "=========================================================" << endl;
        out << "Customer : " << customer.getName() << endl;
        out << "Phone    : " << customer.getPhone() << endl;
        out << line << endl;
        out << left << setw(25) << "Item Name"
            << right << setw(5) << "Qty"
            << setw(10) << "Price"
            << setw(12) << "Total" << endl;
        out << line << endl;

        customer.getOrder().displayItems(out);

        out << line << endl;
        out << fixed << setprecision(2);
        out << left << setw(40) << "Subtotal"
            << right << setw(12) << getSubtotal() << endl;
        out << left << setw(40) << "CGST (2.5%)"
            << right << setw(12) << getCGST() << endl;
        out << left << setw(40) << "SGST (2.5%)"
            << right << setw(12) << getSGST() << endl;
        out << left << setw(40) << "Total GST (5%)"
            << right << setw(12) << getTotalGST() << endl;
        out << line << endl;
        out << left << setw(40) << "GRAND TOTAL (Rs)"
            << right << setw(12) << getGrandTotal() << endl;
        out << "=========================================================" << endl;
    }

    // Show on screen
    void display() const {
        print(cout);
        cout << "          Thank you! Please visit again." << endl;
        cout << "=========================================================" << endl;
    }
};

#endif