# Restaurant Management System (C++ OOP)

A menu-driven console application in C++ to manage a restaurant's menu, take customer orders, and print GST bills. Built to demonstrate Object-Oriented Programming concepts.

## Features

- View menu (ID, name, category, price)
- Place an order with customer name and 10-digit phone number
- View, modify and remove items in the current order
- Generate a GST bill (CGST 2.5% + SGST 2.5%) and save it to a file
- View saved bills
- Admin panel: add, update price, delete and search menu items (by ID or by name)
- Menu is loaded from and saved to `data/menu.txt`
- Input validation and exception handling

## OOP Concepts Used

| Concept | Where |
|---|---|
| Classes and objects | All header files |
| Encapsulation | Private data with getters and setters in `FoodItem`, `OrderItem` |
| Constructors and destructors | All classes; `~Menu()` frees the `FoodItem` objects |
| Inheritance | `Starter`, `MainCourse`, `Dessert`, `Beverage` derive from `FoodItem` |
| Abstraction | `FoodItem` is abstract (pure virtual `getCategory()`) |
| Polymorphism | `Menu` holds `vector<FoodItem*>` and calls virtual `display()` |
| Function overloading | `searchItem(int)` and `searchItem(const string&)` |
| Operator overloading | `operator+`, `operator<<`, `operator+=` in `OrderItem` |
| Composition | `Customer` has `Order`, `Order` has `OrderItem`s, `Menu` has `FoodItem`s |
| Exception handling | `RestaurantException` thrown by `Menu`, caught in the admin panel |
| File handling | `FileManager` saves bills (`orders.txt`) and menu (`menu.txt`) |

## Project Structure

```
RestaurantProject/
├── main.cpp          # User interface and input validation
├── FoodItem.h        # Abstract base class + 4 derived classes
├── Exceptions.h      # Custom exception class
├── Menu.h            # Menu management (add, update, delete, search)
├── OrderItem.h       # One ordered line (with operator overloading)
├── Order.h           # Collection of order items
├── Customer.h        # Customer details + their order
├── Bill.h            # GST calculation and bill printing
├── FileManager.h     # File save/load
└── data/
    └── menu.txt      # Menu data (created automatically)
```

## How to Compile and Run

```bash
g++ -std=c++17 main.cpp -o restaurant
./restaurant
```

Run it from the project folder, because the data files use the relative path `data/`.

## GST Calculation

```
Subtotal    = sum of (price x quantity)
CGST        = 2.5% of subtotal
SGST        = 2.5% of subtotal
Grand Total = Subtotal + CGST + SGST
```

Example: Subtotal 585.00 gives CGST 14.63, SGST 14.63, Grand Total 614.26.

## Sample Bill

```
Subtotal      : 585.00
CGST (2.5%)   : 14.63
SGST (2.5%)   : 14.63
Total GST     : 29.26
Grand Total   : 614.26
```

## Author

Shubham Singh