#pragma once
#include <iostream>
#include <string>
#include <iomanip>

// ---------------------------------------------------------
// EXTRA MARKS: Encapsulation & Operator Overloading
// ---------------------------------------------------------

class Product {
private:
    std::string productID;
    std::string name;
    std::string category;
    double price;
    int stock;

public:
    Product() : productID(""), name(""), category(""), price(0.0), stock(0) {}
    Product(std::string id, std::string n, std::string cat, double p, int s)
        : productID(id), name(n), category(cat), price(p), stock(s) {
    }

    std::string getID() const { return productID; }
    std::string getName() const { return name; }
    std::string getCategory() const { return category; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    void reduceStock(int amount) { stock -= amount; }
    void addStock(int amount) { stock += amount; }

    // Operator Overloading for easy printing
    friend std::ostream& operator<<(std::ostream& os, const Product& p) {
        os << std::left << std::setw(10) << p.productID
            << std::setw(20) << p.name
            << std::setw(15) << p.category
            << std::setw(10) << "$" << p.price
            << "Stock: " << p.stock;
        return os;
    }
};

class Transaction {
private:
    int transactionID;
    double totalAmount;

public:
    Transaction() : transactionID(0), totalAmount(0.0) {}
    Transaction(int id, double total) : transactionID(id), totalAmount(total) {}

    int getID() const { return transactionID; }
    double getTotal() const { return totalAmount; }

    friend std::ostream& operator<<(std::ostream& os, const Transaction& t) {
        os << "TXN ID: " << t.transactionID << " | Total: $" << t.totalAmount;
        return os;
    }
};