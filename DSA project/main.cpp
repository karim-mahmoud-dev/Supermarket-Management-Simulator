#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

// ==========================================
// 1. DATA MODELS
// ==========================================
struct Product {
    string id;
    string name;
    string category;
    double price;
    int stockQuantity;
    Product* next; // For Hash Table collision chaining
};

struct Action {
    string actionType; // "ADD" or "DELETE"
    Product data;      // The product that was added or deleted
    Action* next;      // For Stack linked list
};

struct CartNode {
    Product item;
    int quantityBought;
    CartNode* next;    // For Shopping Cart linked list
};

// ==========================================
// 2. DATA STRUCTURES
// ==========================================

// STACK: For Admin Undo Feature
class UndoStack {
public:
    Action* top;
    UndoStack() { top = nullptr; }

    void push(string type, Product p) {
        Action* newAction = new Action;
        newAction->actionType = type;
        newAction->data = p;
        newAction->next = top;
        top = newAction;
    }

    Action pop() {
        if (top == nullptr) return { "EMPTY", {}, nullptr };
        Action* temp = top;
        Action poppedAction = *temp;
        top = top->next;
        delete temp;
        return poppedAction;
    }

    bool isEmpty() { return top == nullptr; }
};

// HASH TABLE: For Inventory Management
class InventoryHashTable {
private:
    static const int TABLE_SIZE = 100;
    Product* table[TABLE_SIZE];

    int hashFunction(string key) {
        int hash = 0;
        for (size_t i = 0; i < key.length(); i++) {
            hash += key[i];
        }
        return hash % TABLE_SIZE;
    }

public:
    InventoryHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    }

    void insertProduct(Product p) {
        int index = hashFunction(p.id);
        Product* newProduct = new Product;
        *newProduct = p;
        newProduct->next = nullptr;

        if (table[index] == nullptr) {
            table[index] = newProduct;
        }
        else {
            Product* temp = table[index];
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newProduct;
        }
    }

    Product* searchById(string id) {
        int index = hashFunction(id);
        Product* temp = table[index];
        while (temp != nullptr) {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    Product* searchByName(string name) {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Product* temp = table[i];
            while (temp != nullptr) {
                if (temp->name == name) return temp;
                temp = temp->next;
            }
        }
        return nullptr;
    }

    bool deleteProduct(string id, Product& deletedData) {
        int index = hashFunction(id);
        Product* temp = table[index];
        Product* prev = nullptr;

        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) return false;

        deletedData = *temp;

        if (prev == nullptr) {
            table[index] = temp->next;
        }
        else {
            prev->next = temp->next;
        }
        delete temp;
        return true;
    }

    void displayInventory() {
        cout << left << setw(10) << "ID" << setw(25) << "Name" << setw(20) << "Category" << setw(10) << "Price" << "Stock\n";
        cout << "----------------------------------------------------------------------\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            Product* temp = table[i];
            while (temp != nullptr) {
                cout << left << setw(10) << temp->id << setw(25) << temp->name << setw(20) << temp->category << "$" << setw(9) << temp->price << temp->stockQuantity << "\n";
                temp = temp->next;
            }
        }
    }

    void saveToFile(string filename) {
        ofstream outFile(filename);
        for (int i = 0; i < TABLE_SIZE; i++) {
            Product* temp = table[i];
            while (temp != nullptr) {
                outFile << temp->id << "|" << temp->name << "|" << temp->category << "|" << temp->price << "|" << temp->stockQuantity << "\n";
                temp = temp->next;
            }
        }
        outFile.close();
    }

    void loadFromFile(string filename) {
        ifstream inFile(filename);
        if (!inFile) return;

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string token;
            Product p;

            getline(ss, p.id, '|');
            getline(ss, p.name, '|');
            getline(ss, p.category, '|');

            getline(ss, token, '|');
            if (!token.empty()) p.price = stod(token);

            getline(ss, token, '|');
            if (!token.empty()) p.stockQuantity = stoi(token);

            insertProduct(p);
        }
        inFile.close();
    }
};

// LINKED LIST: For Shopping Cart
class ShoppingCart {
public:
    CartNode* head;
    ShoppingCart() { head = nullptr; }

    void addItem(Product item, int quantity) {
        CartNode* newNode = new CartNode;
        newNode->item = item;
        newNode->quantityBought = quantity;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
        }
        else {
            CartNode* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNode;
        }
    }

    void generateReceipt(string filename) {
        if (head == nullptr) {
            cout << "Cart is empty!\n";
            return;
        }

        ofstream outFile(filename);
        double grandTotal = 0.0;

        outFile << "===== SUPERMARKET RECEIPT =====\n";
        outFile << left << setw(25) << "Item" << setw(10) << "Qty" << setw(10) << "Price" << "Subtotal\n";
        outFile << "--------------------------------------------------------\n";

        CartNode* temp = head;
        while (temp != nullptr) {
            double subtotal = temp->quantityBought * temp->item.price;
            grandTotal += subtotal;
            outFile << left << setw(25) << temp->item.name << setw(10) << temp->quantityBought << "$" << setw(9) << temp->item.price << "$" << subtotal << "\n";
            temp = temp->next;
        }
        outFile << "--------------------------------------------------------\n";
        outFile << "GRAND TOTAL: $" << grandTotal << "\n";
        outFile << "Thank you for shopping with us!\n";
        outFile.close();

        cout << "Receipt generated successfully: " << filename << "\n";

        // Clear cart after checkout
        while (head != nullptr) {
            CartNode* toDelete = head;
            head = head->next;
            delete toDelete;
        }
    }
};

// ==========================================
// 3. GLOBAL VARIABLES
// ==========================================
InventoryHashTable inventory;
UndoStack adminStack;

// ==========================================
// 4. USER MENUS
// ==========================================
void adminMenu() {
    int choice;
    while (true) {
        cout << "\n--- ADMIN MENU ---\n";
        cout << "1. Add Product\n2. Delete Product\n3. Search Product (ID/Name)\n";
        cout << "4. Undo Last Action\n5. Display Inventory\n6. Save & Logout\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            Product p;
            cout << "ID: ";
            cin >> p.id;

            cin.ignore(); // Clears the newline character left by cin

            cout << "Name: ";
            getline(cin, p.name);

            cout << "Category: ";
            getline(cin, p.category);

            cout << "Price: ";
            cin >> p.price;

            cout << "Stock Quantity: ";
            cin >> p.stockQuantity;

            inventory.insertProduct(p);
            adminStack.push("ADD", p);
            cout << "Product added!\n";
        }
        else if (choice == 2) {
            string id;
            cout << "Enter ID to delete: "; cin >> id;
            Product deletedData;
            if (inventory.deleteProduct(id, deletedData)) {
                adminStack.push("DELETE", deletedData);
                cout << "Product deleted!\n";
            }
            else {
                cout << "Product not found.\n";
            }
        }
        else if (choice == 3) {
            int searchType;
            cout << "1. Search by ID\n2. Search by Name\nChoice: "; cin >> searchType;
            string term;
            cout << "Enter search term: ";
            cin.ignore();
            getline(cin, term);

            Product* found = (searchType == 1) ? inventory.searchById(term) : inventory.searchByName(term);

            if (found) cout << "Found: " << found->name << " | Stock: " << found->stockQuantity << " | $" << found->price << "\n";
            else cout << "Not found.\n";
        }
        else if (choice == 4) {
            Action lastAction = adminStack.pop();
            if (lastAction.actionType == "EMPTY") {
                cout << "Nothing to undo.\n";
            }
            else if (lastAction.actionType == "ADD") {
                Product dummy;
                inventory.deleteProduct(lastAction.data.id, dummy);
                cout << "Undo successful: Removed newly added item (" << lastAction.data.name << ").\n";
            }
            else if (lastAction.actionType == "DELETE") {
                inventory.insertProduct(lastAction.data);
                cout << "Undo successful: Restored deleted item (" << lastAction.data.name << ").\n";
            }
        }
        else if (choice == 5) {
            inventory.displayInventory();
        }
        else if (choice == 6) {
            inventory.saveToFile("inventory.txt");
            cout << "Inventory saved. Logging out...\n";
            break;
        }
    }
}

void customerMenu() {
    ShoppingCart cart;
    int choice;
    while (true) {
        cout << "\n--- CUSTOMER MENU ---\n";
        cout << "1. View Inventory\n2. Add Item to Cart\n3. Checkout\n4. Logout\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            inventory.displayInventory();
        }
        else if (choice == 2) {
            string id;
            cout << "Enter Product ID to buy: "; cin >> id;
            Product* found = inventory.searchById(id);

            if (found != nullptr && found->stockQuantity > 0) {
                int qty;
                cout << "Item found: " << found->name << ". Stock available: " << found->stockQuantity << "\n";
                cout << "How many do you want to buy? "; cin >> qty;

                if (qty > 0 && qty <= found->stockQuantity) {
                    cart.addItem(*found, qty);
                    found->stockQuantity -= qty;
                    cout << qty << " " << found->name << "(s) added to cart.\n";
                }
                else {
                    cout << "Invalid quantity. Not enough stock.\n";
                }
            }
            else {
                cout << "Item not found or out of stock.\n";
            }
        }
        else if (choice == 3) {
            cart.generateReceipt("receipt.txt");
            inventory.saveToFile("inventory.txt");
            cout << "Checked out! Please check 'receipt.txt'.\n";
        }
        else if (choice == 4) {
            break;
        }
    }
}

// ==========================================
// 5. MAIN MENU (SWITCH USER LOGIC)
// ==========================================
int main() {
    inventory.loadFromFile("inventory.txt");
    int loginChoice;

    while (true) {
        cout << "\n====================================\n";
        cout << " SUPERMARKET MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Login as Admin\n2. Login as Customer\n3. Exit System\nChoice: ";
        cin >> loginChoice;

        if (loginChoice == 1) adminMenu();
        else if (loginChoice == 2) customerMenu();
        else if (loginChoice == 3) {
            inventory.saveToFile("inventory.txt");
            cout << "System shutting down safely. Goodbye!\n";
            break;
        }
    }
    return 0;
}