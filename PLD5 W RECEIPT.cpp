#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Item {
    string name;
    double price;
    int quantity;
};

struct CartItem {
    string name;
    int quantity;
    double subtotal;
};

void displayMenu(Item items[], int size) {
    cout << "\n==============================\n";
    cout << "        MILK TEA MENU\n";
    cout << "==============================\n";
    cout << left << setw(5) << "No."
         << setw(20) << "Item"
         << setw(10) << "Price"
         << "Stock\n";

    for (int i = 0; i < size; i++) {
        cout << left << setw(5) << i + 1
             << setw(20) << items[i].name
             << setw(10) << items[i].price
             << items[i].quantity << endl;
    }
}

int main() {
    const int SIZE = 3;

    // Inventory
    Item items[SIZE] = {
        {"Classic Milk Tea", 65.00, 20},
        {"Wintermelon", 75.00, 15},
        {"Cheesecake Milk Tea", 90.00, 10}
    };

    // Cart storage (max 50 different purchases)
    CartItem cart[50];
    int cartCount = 0;

    int choice, qty;
    double total = 0;
    char again;

    cout << "Welcome to LORITEA MILK TEA SHOP!\n";

    do {
        displayMenu(items, SIZE);

        cout << "\nEnter item number to order: ";
        cin >> choice;

        if (choice < 1 || choice > SIZE) {
            cout << "Invalid choice!\n";
            continue;
        }

        Item &selected = items[choice - 1];

        cout << "Enter quantity: ";
        cin >> qty;

        if (qty <= 0) {
            cout << "Invalid quantity!\n";
        }
        else if (qty > selected.quantity) {
            cout << "Not enough stock!\n";
        }
        else {
            double cost = qty * selected.price;

            // Deduct from inventory
            selected.quantity -= qty;

            // Add to total
            total += cost;

            // Save to cart
            cart[cartCount].name = selected.name;
            cart[cartCount].quantity = qty;
            cart[cartCount].subtotal = cost;
            cartCount++;

            cout << "\n----------------------------------\n";
            cout << "Added to cart:\n";
            cout << selected.name << " x" << qty 
                 << " = " << cost << endl;
            cout << "Current Total: " << total << endl;
            cout << "----------------------------------\n";
        }

        cout << "\nWould you like to purchase another item? (y/n): ";
        cin >> again;

    } while (again == 'y' || again == 'Y');

    // ==============================
    // PRINT FULL RECEIPT
    // ==============================

    cout << "\n\n==============================\n";
    cout << "            RECEIPT\n";
    cout << "==============================\n";

    cout << left << setw(20) << "Item"
         << setw(10) << "Qty"
         << "Subtotal\n";

    for (int i = 0; i < cartCount; i++) {
        cout << left << setw(20) << cart[i].name
             << setw(10) << cart[i].quantity
             << "" << cart[i].subtotal << endl;
    }

    cout << "------------------------------\n";
    cout << "TOTAL BILL: " << total << endl;
    cout << "==============================\n";
    cout << "Thank you for ordering at RAESTEA!\n";

    return 0;
}

