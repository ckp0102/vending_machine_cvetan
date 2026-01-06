/**
 * Simple Vending Machine Program
 * 
 * Features:
 * 1. Stock System: Items decrease when bought. Users cannot buy if Stock is 0.
 * 2. Intelligence System: Suggests a "Snack" if you buy a "Drink", and vice versa.
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // For formatting currency

using namespace std;

// Updated structure to include 'type' for the Intelligence System
struct Product {
    int id;
    string name;
    double price;
    int stock;
    string type; // "Drink" or "Snack"
};

int main() {
    // Initialize Inventory
    // Note: 'Coffee' has low stock (1) so you can test it running out easily.
    vector<Product> inventory = {
        {101, "Cola",      1.50, 5, "Drink"},
        {102, "Chips",     1.20, 5, "Snack"},
        {103, "Chocolate", 1.00, 5, "Snack"},
        {104, "Water",     0.80, 5, "Drink"},
        {105, "Coffee",    2.00, 1, "Drink"} 
    };

    double userBalance = 0.0;
    bool running = true;
    int choice;

    cout << "--- Welcome to the Smart Vending Machine ---" << endl;

    while (running) {
        // --- DISPLAY MENU ---
        cout << "\n-----------------------------------" << endl;
        cout << "Current Balance: $" << fixed << setprecision(2) << userBalance << endl;
        cout << "-----------------------------------" << endl;
        cout << "ID\tProduct\t\tPrice\tStock" << endl;
        
        for (int i = 0; i < inventory.size(); i++) {
            cout << inventory[i].id << "\t" 
                 << inventory[i].name << "\t\t$" 
                 << inventory[i].price << "\t";
            
            // Visual check for Stock System
            if (inventory[i].stock == 0) {
                cout << "[OUT OF STOCK]" << endl;
            } else {
                cout << inventory[i].stock << endl;
            }
        }
        cout << "-----------------------------------" << endl;

        cout << "1. Insert Money" << endl;
        cout << "2. Buy Item" << endl;
        cout << "3. Exit & Get Change" << endl;
        cout << "Enter choice: ";
        
        cin >> choice;

        // Simple error check for non-number input
        if (cin.fail()) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (choice == 1) {
            // --- INSERT MONEY ---
            double amount;
            cout << "Enter amount to insert: $";
            cin >> amount;
            if (amount > 0) userBalance += amount;

        } else if (choice == 2) {
            // --- BUY ITEM ---
            int inputID;
            cout << "Enter Product ID: ";
            cin >> inputID;

            bool found = false;

            for (int i = 0; i < inventory.size(); i++) {
                if (inventory[i].id == inputID) {
                    found = true;
                    
                    // --- STOCK SYSTEM LOGIC ---
                    if (inventory[i].stock <= 0) {
                        cout << "Error: " << inventory[i].name << " is sold out!" << endl;
                    }
                    else if (userBalance < inventory[i].price) {
                        cout << "Error: Insufficient funds." << endl;
                    }
                    else {
                        // Successful Purchase
                        userBalance -= inventory[i].price;
                        inventory[i].stock--; // Decrease stock
                        cout << "*** Dispensing " << inventory[i].name << " ***" << endl;

                        // --- INTELLIGENCE SYSTEM LOGIC ---
                        // Checks the 'type' of item bought and suggests the opposite
                        cout << "\n[Smart Suggestion]: ";
                        if (inventory[i].type == "Drink") {
                            cout << "How about a nice Snack to go with your drink?" << endl;
                        } else if (inventory[i].type == "Snack") {
                            cout << "Thirsty? Grab a cold Drink with that!" << endl;
                        }
                    }
                    break; 
                }
            }
            if (!found) cout << "Invalid ID." << endl;

        } else if (choice == 3) {
            // --- EXIT ---
            cout << "Returning change: $" << userBalance << endl;
            running = false;
        }
    }
    return 0;
}
