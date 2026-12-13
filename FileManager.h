// FileManager.h
// Saves bills to a file and reads them back.
// FILE HANDLING: uses ofstream (write) and ifstream (read).

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>     // ofstream and ifstream
#include <string>
#include "Bill.h"
using namespace std;

class FileManager {
private:
    string filePath;

public:
    FileManager(const string& path) : filePath(path) {}

    // Append one bill at the end of the file.
    // Returns true if saved, false if the file could not be opened.
    bool saveBill(const Bill& bill) const {
        ofstream file(filePath, ios::app);   // ios::app = add at the end

        if (!file.is_open()) {
            cout << "Error: Could not open " << filePath << " for writing." << endl;
            return false;
        }

        bill.print(file);   // Same print() we use for the screen
        file << endl;
        file.close();
        return true;
    }

    // Read the whole file and show it on screen.
    void showSavedBills() const {
        ifstream file(filePath);

        if (!file.is_open()) {
            cout << "No saved orders found yet." << endl;
            return;
        }

        string line;
        bool anyLine = false;
        while (getline(file, line)) {    // read one line at a time
            cout << line << endl;
            anyLine = true;
        }
        file.close();

        if (!anyLine) {
            cout << "No saved orders found yet." << endl;
        }
    }
};

#endif