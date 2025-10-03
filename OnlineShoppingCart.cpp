#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Structure to represent an item in the cart
struct CartItem {
    string name;
    double price;
    int quantity;
};

// Function prototypes
void displayMenu();
void addItem(vector<CartItem> &cart);
void viewCart(const vector<CartItem> &cart);
void calculateTotal(const vector<CartItem> &cart);
void saveCartToFile(const vector<CartItem> &cart);
void removeItem(vector<CartItem> &cart);

int main() {
    vector<CartItem> shoppingCart;
    int choice;
    
    cout << "=== ONLINE SHOPPING CART ===" << endl;
    
    do {
        displayMenu();
        cout << "Enter your choice (1-5): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                addItem(shoppingCart);
                break;
            case 2:
                viewCart(shoppingCart);
                break;
            case 3:
                removeItem(shoppingCart);
                break;
            case 4:
                calculateTotal(shoppingCart);
                break;
            case 5:
                saveCartToFile(shoppingCart);
                cout << "Thank you for shopping with us!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        cout << endl;
    } while(choice != 5);
    
    return 0;
}

void displayMenu() {
    cout << "\n===== SHOPPING CART MENU =====" << endl;
    cout << "1. Add item to cart" << endl;
    cout << "2. View cart items" << endl;
    cout << "3. Remove item from cart" << endl;
    cout << "4. Calculate total" << endl;
    cout << "5. Save cart and exit" << endl;
    cout << "==============================" << endl;
}

void addItem(vector<CartItem> &cart) {
    CartItem newItem;
    
    cout << "\n--- Add Item to Cart ---" << endl;
    cout << "Enter item name: ";
    cin.ignore();
    getline(cin, newItem.name);
    
    cout << "Enter item price: $";
    cin >> newItem.price;
    
    cout << "Enter quantity: ";
    cin >> newItem.quantity;
    
    // Check if item already exists in cart
    bool itemExists = false;
    for(auto &item : cart) {
        if(item.name == newItem.name) {
            item.quantity += newItem.quantity;
            itemExists = true;
            cout << "Item quantity updated in cart!" << endl;
            break;
        }
    }
    
    if(!itemExists) {
        cart.push_back(newItem);
        cout << "Item added to cart successfully!" << endl;
    }
}

void viewCart(const vector<CartItem> &cart) {
    if(cart.empty()) {
        cout << "\nYour cart is empty!" << endl;
        return;
    }
    
    cout << "\n--- Your Shopping Cart ---" << endl;
    cout << setw(20) << left << "Item Name" 
         << setw(10) << right << "Price" 
         << setw(10) << "Quantity" 
         << setw(15) << "Subtotal" << endl;
    cout << string(55, '-') << endl;
    
    for(const auto &item : cart) {
        double subtotal = item.price * item.quantity;
        cout << setw(20) << left << item.name
             << setw(10) << right << fixed << setprecision(2) << item.price
             << setw(10) << item.quantity
             << setw(15) << fixed << setprecision(2) << subtotal << endl;
    }
}

void removeItem(vector<CartItem> &cart) {
    if(cart.empty()) {
        cout << "\nYour cart is empty!" << endl;
        return;
    }
    
    viewCart(cart);
    string itemName;
    
    cout << "\nEnter the name of the item to remove: ";
    cin.ignore();
    getline(cin, itemName);
    
    for(auto it = cart.begin(); it != cart.end(); ++it) {
        if(it->name == itemName) {
            cart.erase(it);
            cout << "Item removed from cart successfully!" << endl;
            return;
        }
    }
    
    cout << "Item not found in cart!" << endl;
}

void calculateTotal(const vector<CartItem> &cart) {
    if(cart.empty()) {
        cout << "\nYour cart is empty!" << endl;
        return;
    }
    
    double total = 0.0;
    
    cout << "\n--- Cart Total Calculation ---" << endl;
    cout << setw(20) << left << "Item Name" 
         << setw(10) << right << "Price" 
         << setw(10) << "Quantity" 
         << setw(15) << "Subtotal" << endl;
    cout << string(55, '-') << endl;
    
    for(const auto &item : cart) {
        double subtotal = item.price * item.quantity;
        total += subtotal;
        cout << setw(20) << left << item.name
             << setw(10) << right << fixed << setprecision(2) << item.price
             << setw(10) << item.quantity
             << setw(15) << fixed << setprecision(2) << subtotal << endl;
    }
    
    cout << string(55, '=') << endl;
    cout << setw(40) << left << "TOTAL AMOUNT:" 
         << setw(15) << right << fixed << setprecision(2) << "$" << total << endl;
}

void saveCartToFile(const vector<CartItem> &cart) {
    ofstream outFile("shopping_cart.txt");
    
    if(!outFile) {
        cout << "Error creating file!" << endl;
        return;
    }
    
    outFile << "=== SHOPPING CART RECEIPT ===" << endl;
    outFile << "Date: [Add date here]" << endl << endl;
    
    if(cart.empty()) {
        outFile << "Your cart is empty!" << endl;
    } else {
        outFile << setw(20) << left << "Item Name" 
                << setw(10) << right << "Price" 
                << setw(10) << "Quantity" 
                << setw(15) << "Subtotal" << endl;
        outFile << string(55, '-') << endl;
        
        double total = 0.0;
        for(const auto &item : cart) {
            double subtotal = item.price * item.quantity;
            total += subtotal;
            outFile << setw(20) << left << item.name
                    << setw(10) << right << fixed << setprecision(2) << item.price
                    << setw(10) << item.quantity
                    << setw(15) << fixed << setprecision(2) << subtotal << endl;
        }
        
        outFile << string(55, '=') << endl;
        outFile << setw(40) << left << "TOTAL AMOUNT:" 
                << setw(15) << right << fixed << setprecision(2) << "$" << total << endl;
    }
    
    outFile.close();
    cout << "Cart data saved to 'shopping_cart.txt' successfully!" << endl;
}