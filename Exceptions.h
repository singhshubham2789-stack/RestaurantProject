// Exceptions.h - custom exception class (Exception Handling)
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>
using namespace std;

class RestaurantException : public exception {
private:
    string message;
public:
    RestaurantException(const string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif
