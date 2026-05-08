# Supermarket Management Simulator

A robust, dual-role terminal application built in C++ that simulates a complete supermarket management system. This project demonstrates strong foundations in Object-Oriented Programming (OOP), custom Data Structures and Algorithms (DSA), and persistent data management via File I/O.

## 🚀 Features

### Admin (Inventory Management)
* **Add/Delete Products:** Dynamically update the store's inventory.
* **Instant Lookups:** Search for products by ID in $O(1)$ time using a custom Hash Table.
* **Action Reversal:** Made a mistake? Use the Undo feature to instantly revert the last added or deleted item.
* **Database Persistence:** Inventory is automatically saved and parsed from delimited text files, ensuring no data loss between sessions.

### Customer (Shopping Experience)
* **Dynamic Shopping Cart:** Add multiple quantities of items to a cart without fixed memory constraints.
* **Real-time Stock Updates:** Purchasing an item immediately deducts from the master inventory.
* **Automated Checkout:** Generates a formatted `receipt.txt` calculating individual subtotals and the grand total.

## 🧠 Under the Hood (Custom Data Structures)

To maximize performance and demonstrate algorithmic proficiency, this system avoids standard template libraries (STL) for core mechanics, utilizing custom-built structures using raw pointers:

* **Hash Table (with Separate Chaining):** Acts as the core inventory database. Utilizes a custom hash function for $O(1)$ ID lookups and implements Linked Lists at each index to resolve hash collisions safely.
* **Stack (LIFO):** Powers the Admin Undo feature. Every inventory modification creates an `Action` node pushed to the top of the stack, allowing for instant, chronological state reversal.
* **Singly Linked List:** Drives the Customer Shopping Cart. Allocates memory dynamically as customers add items, ensuring zero wasted memory footprint compared to fixed-size arrays.

## 🛠️ Technical Stack
* **Language:** C++ (Standard standard features, raw pointers, file streams)
* **Concepts:** OOP (Encapsulation, Structs/Classes), Memory Management, Hashing, File I/O Delimiter Parsing.

## ⚙️ How to Run
1. Clone the repository to your local machine.
2. Compile the `main.cpp` file using any standard C++ compiler (e.g., `g++ main.cpp -o Supermarket`).
3. Run the executable.
4. *Note: The system will automatically generate `inventory.txt` and `receipt.txt` in the same directory upon first use.*
