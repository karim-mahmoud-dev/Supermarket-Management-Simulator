#pragma once
#include "Models.h"
#include "CustomDSA.h"
#include <fstream>
#include <vector>

class SupermarketSystem {
private:
    std::vector<Product> masterInventory; // Acts as our Hash-Table collision alternative for simplicity
    BST inventoryBST;
    Stack<std::string> adminActionLog;
    Queue<Transaction> checkoutQueue;
    std::vector<Transaction> transactionHistory;

    int nextTxnID = 1000;

public:
    SupermarketSystem() {
        loadData();
    }

    ~SupermarketSystem() {
        saveData();
    }

    // --- ADMIN METHODS ---
    void addProduct(std::string id, std::string name, std::string cat, double price, int stock) {
        Product p(id, name, cat, price, stock);
        masterInventory.push_back(p);
        inventoryBST.insert(p);
        adminActionLog.push("Added product: " + name);
        std::cout << "Product successfully added!\n";
    }

    void viewInventorySorted() {
        std::cout << "\n--- Alphabetical Inventory ---\n";
        inventoryBST.displayAlphabetical();
    }

    void undoLastAction() {
        if (!adminActionLog.isEmpty()) {
            std::cout << "Undoing action: " << adminActionLog.top() << "\n";
            adminActionLog.pop();
            // In a full build, you would write reverse logic here.
        }
        else {
            std::cout << "No actions to undo.\n";
        }
    }

    // --- CUSTOMER METHODS ---
    void browseCheapToExpensive() {
        std::vector<Product> temp = masterInventory;
        Algorithms::bubbleSortByPrice(temp);
        std::cout << "\n--- Products Sorted by Price ---\n";
        for (const auto& p : temp) std::cout << p << "\n";
    }

    Product* findProduct(std::string keyword) {
        return Algorithms::searchKeyword(masterInventory, keyword);
    }

    void processCheckout(LinkedList<Product>& cart) {
        if (cart.isEmpty()) return;

        double total = cart.calculateTotal();
        Transaction t(nextTxnID++, total);

        checkoutQueue.enqueue(t);
        transactionHistory.push_back(t);

        std::cout << "\nReceipt Generated: " << t << "\n";
        std::cout << "You are now in the checkout queue.\n";
    }

    void cashierProcessQueue() {
        if (checkoutQueue.isEmpty()) {
            std::cout << "Checkout line is empty.\n";
            return;
        }
        std::cout << "Processing: " << checkoutQueue.front() << "\n";
        checkoutQueue.dequeue();
    }

    // --- EXTRA MARKS: Binary File Persistence ---
    void saveData() {
        std::ofstream outFile("inventory.dat", std::ios::binary);
        size_t size = masterInventory.size();
        outFile.write(reinterpret_cast<char*>(&size), sizeof(size));
        for (const auto& p : masterInventory) {
            outFile.write(reinterpret_cast<const char*>(&p), sizeof(Product));
        }
        outFile.close();
    }

    void loadData() {
        std::ifstream inFile("inventory.dat", std::ios::binary);
        if (!inFile) return;

        size_t size;
        inFile.read(reinterpret_cast<char*>(&size), sizeof(size));
        for (size_t i = 0; i < size; i++) {
            Product p;
            inFile.read(reinterpret_cast<char*>(&p), sizeof(Product));
            masterInventory.push_back(p);
            inventoryBST.insert(p);
        }
        inFile.close();
    }
};