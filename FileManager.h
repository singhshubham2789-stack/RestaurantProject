// FileManager.h
// File handling for bills (data/orders.txt) and the menu (data/menu.txt)

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Bill.h"
#include "Menu.h"
using namespace std;

class FileManager {
private:
    string billPath;
    string menuPath;

public:
    FileManager(const string& bills, const string& menu)
        : billPath(bills), menuPath(menu) {}

    // ----- Bills -----
    bool saveBill(const Bill& bill) const {
        ofstream file(billPath, ios::app);
        if (!file.is_open()) {
            cout << "Error: Could not open " << billPath << " for writing." << endl;
            return false;
        }
        bill.print(file);
        file << endl;
        file.close();
        return true;
    }

    void showSavedBills() const {
        ifstream file(billPath);
        if (!file.is_open()) {
            cout << "No saved orders found yet." << endl;
            return;
        }
        string line;
        bool anyLine = false;
        while (getline(file, line)) {
            cout << line << endl;
            anyLine = true;
        }
        file.close();
        if (!anyLine) cout << "No saved orders found yet." << endl;
    }

    // ----- Menu (format: category|id|name|price) -----
    bool saveMenu(const Menu& menu) const {
        ofstream file(menuPath);   // overwrite whole file
        if (!file.is_open()) {
            cout << "Error: Could not save menu to " << menuPath << endl;
            return false;
        }
        for (int i = 0; i < menu.getSize(); i++) {
            const FoodItem& f = menu.at(i);
            file << f.getCategory() << "|" << f.getId() << "|"
                 << f.getName() << "|" << f.getPrice() << endl;
        }
        file.close();
        return true;
    }

    // Returns true if at least one item was loaded
    bool loadMenu(Menu& menu) const {
        ifstream file(menuPath);
        if (!file.is_open()) return false;

        string line;
        int count = 0;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string category, idText, name, priceText;
            getline(ss, category, '|');
            getline(ss, idText, '|');
            getline(ss, name, '|');
            getline(ss, priceText, '|');
            try {
                menu.addItem(category, stoi(idText), name, stod(priceText));
                count++;
            } catch (const exception& e) {
                cout << "Skipped a bad line in menu file: " << e.what() << endl;
            }
        }
        file.close();
        return count > 0;
    }
};

#endif