#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include "Models.h"

// ---------------------------------------------------------
// CORE MARKS: Linked List, Stack, Queue, BST, Search, Sort
// EXTRA MARKS: Templates & Smart Pointers (std::shared_ptr)
// ---------------------------------------------------------

// 1. LINKED LIST (For Shopping Cart)
template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        std::shared_ptr<Node> next;
        Node(T val) : data(val), next(nullptr) {}
    };
    std::shared_ptr<Node> head;

public:
    LinkedList() : head(nullptr) {}

    void insert(T val) {
        auto newNode = std::make_shared<Node>(val);
        if (!head) { head = newNode; return; }
        auto temp = head;
        while (temp->next) { temp = temp->next; }
        temp->next = newNode;
    }

    void display() const {
        auto temp = head;
        while (temp) {
            std::cout << temp->data << "\n";
            temp = temp->next;
        }
    }

    // Get total price specifically for Cart logic
    double calculateTotal() const {
        double total = 0;
        auto temp = head;
        while (temp) {
            total += temp->data.getPrice();
            temp = temp->next;
        }
        return total;
    }
    bool isEmpty() const { return head == nullptr; }
};

// 2. STACK (For Admin Undo Feature)
template <typename T>
class Stack {
private:
    std::vector<T> elements; // Using vector internally for simplicity
public:
    void push(const T& val) { elements.push_back(val); }
    void pop() { if (!elements.empty()) elements.pop_back(); }
    T top() const { return elements.back(); }
    bool isEmpty() const { return elements.empty(); }
};

// 3. QUEUE (For Checkout Line)
template <typename T>
class Queue {
private:
    struct Node {
        T data;
        std::shared_ptr<Node> next;
        Node(T val) : data(val), next(nullptr) {}
    };
    std::shared_ptr<Node> frontNode, rearNode;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr) {}
    void enqueue(T val) {
        auto newNode = std::make_shared<Node>(val);
        if (!rearNode) { frontNode = rearNode = newNode; return; }
        rearNode->next = newNode;
        rearNode = newNode;
    }
    void dequeue() {
        if (!frontNode) return;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
    }
    T front() const { return frontNode->data; }
    bool isEmpty() const { return frontNode == nullptr; }
};

// 4. BINARY SEARCH TREE (For Alphabetical Inventory Viewing)
class BST {
private:
    struct TreeNode {
        Product data;
        std::shared_ptr<TreeNode> left, right;
        TreeNode(Product p) : data(p), left(nullptr), right(nullptr) {}
    };
    std::shared_ptr<TreeNode> root;

    void insertHelper(std::shared_ptr<TreeNode>& node, Product p) {
        if (!node) { node = std::make_shared<TreeNode>(p); return; }
        if (p.getName() < node->data.getName()) insertHelper(node->left, p);
        else insertHelper(node->right, p);
    }

    void inorderHelper(std::shared_ptr<TreeNode> node) const {
        if (!node) return;
        inorderHelper(node->left);
        std::cout << node->data << "\n";
        inorderHelper(node->right);
    }

public:
    BST() : root(nullptr) {}
    void insert(Product p) { insertHelper(root, p); }
    void displayAlphabetical() const { inorderHelper(root); }
};

// 5. ALGORITHMS NAMESPACE (Sorting & Searching)
namespace Algorithms {
    // Sequential Search
    Product* searchKeyword(std::vector<Product>& inventory, const std::string& keyword) {
        for (auto& p : inventory) {
            // Basic substring match
            if (p.getName().find(keyword) != std::string::npos) return &p;
        }
        return nullptr;
    }

    // Binary Search (Requires sorted array - finding transactions by ID)
    int binarySearchTransaction(const std::vector<Transaction>& txns, int targetID) {
        int left = 0, right = txns.size() - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (txns[mid].getID() == targetID) return mid;
            if (txns[mid].getID() < targetID) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    // Bubble Sort (Sort by Price)
    void bubbleSortByPrice(std::vector<Product>& arr) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j].getPrice() > arr[j + 1].getPrice()) {
                    std::swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}