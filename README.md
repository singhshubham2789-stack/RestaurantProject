# Restaurant Management System (C++ OOP)

A menu-driven console application written in C++ that lets a customer view the menu, place and modify orders, and generate a final bill with GST. Bills are saved to a file.

## Features

- View the food menu
- Place an order (item ID + quantity)
- Modify the quantity of an item in the order
- Remove an item from the order
- Generate the final bill with CGST + SGST (5% GST in total)
- Save every bill to `data/orders.txt` and view saved bills later
- Input validation for menu choices, quantity, name and phone number

## OOP Concepts Used

| Concept | Where it is used |
|---|---|
| **Classes and Objects** | `FoodItem`, `Menu`, `OrderItem`, `Order`, `Customer`, `Bill`, `FileManager` |
| **Encapsulation** | Private data members with getters/setters. `FoodItem::setPrice()` rejects zero or negative prices; `OrderItem::setQuantity()` rejects quantity below 1 |
| **Operator Overloading** | `OrderItem::operator+`, `operator<<` (friend), and `double += OrderItem` for bill calculation |
| **Composition** | `Customer` has an `Order`, `Order` has `OrderItem`s, `OrderItem` has a `FoodItem`, `Menu` has `FoodItem`s |
| **File Handling** | `FileManager` uses `ofstream` (append mode) and `ifstream` to save and read bills |

## Project Structure

```
RestaurantProject/
├── main.cpp          # Menu-driven program and user input
├── FoodItem.h        # One dish (id, name, price)
├── Menu.h            # List of all dishes
├── OrderItem.h       # One order line (dish + quantity), operator overloading
├── Order.h           # Customer's complete order
├── Customer.h        # Customer details + their order
├── Bill.h            # GST calculation and bill printing
├── FileManager.h     # Saving and reading bills
└── data/             # Bills are saved here as orders.txt
```

## How to Compile and Run

Requires a C++ compiler (g++ or clang) with C++17 support.

```bash
g++ -std=c++17 main.cpp -o restaurant
./restaurant
```

Run the program from the project folder so that the `data/` folder is found.

## GST Calculation

GST on restaurant food is 5%, split into 2.5% CGST and 2.5% SGST. Each tax is rounded to paise.

```
Subtotal      = sum of (price x quantity)
CGST          = Subtotal x 2.5%
SGST          = Subtotal x 2.5%
Grand Total   = Subtotal + CGST + SGST
```

Example: Subtotal 585.00 → CGST 14.63 + SGST 14.63 → Grand Total 614.26

## Sample Bill

```
=========================================================
              RESTAURANT MANAGEMENT SYSTEM
                      FINAL BILL
=========================================================
Customer : Shubham
Phone    : 7845678990
---------------------------------------------------------
Item Name                  Qty     Price       Total
---------------------------------------------------------
Veg Burger                   3    129.00      387.00
Masala Dosa                  2     99.00      198.00
---------------------------------------------------------
Subtotal                                      585.00
CGST (2.5%)                                    14.63
SGST (2.5%)                                    14.63
Total GST (5%)                                 29.26
---------------------------------------------------------
GRAND TOTAL (Rs)                              614.26
=========================================================
```

## Possible Improvements

- Load the menu from a file
- Add bill number and date/time
- Support multiple customers
- Use inheritance for different types of menu items

## Author

Shubham Singh
GitHub: [singhshubham2789-stack](https://github.com/singhshubham2789-stack) 