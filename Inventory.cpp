//Name: Ethan Hofsteen
//Date: 3/21/26
//Class: MSCI-272
//Purpose: Define functions for Inventory class outlined in Inventory.h
#include "Inventory.h"
#include <iostream>
#include <algorithm>

// Constructor
Inventory::Inventory() {
    head = nullptr;
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    // Delete all Book objects to prevent memory leaks
    Node* curr = head;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        delete curr->data;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }
    Node* newNode = new Node;
    newNode->data = bookPtr;
    newNode->next = nullptr;
    // In use when list is empty or a new book goes to front
    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
    }
    // In use when trying to find correct insertion point when inventory is not empty
    else {
        Node* curr = head;
        while (curr->next != nullptr && curr->next->data->getTitle() < bookPtr->getTitle()) {
            curr = curr->next;
        }
        // Insert the new node after the correct curr node is found
        newNode->next = curr->next;
        curr->next = newNode;
    }

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    Node* curr = head;

    //If list is empty
    if (curr ==nullptr) {
        std::cout << "Inventory is empty.\n";
        return;
    }
    //Iterate through book list
    while (curr != nullptr) {
        curr->data->displayInfo(); //Calls Book class display
        curr = curr->next;
    }
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    Node* curr = head;
    Node* prev = nullptr;

    while (curr != nullptr) {
        if (curr->data->getTitle() == title) {
            std::cout << "Removing book: " << curr->data->getTitle() << "\n";

            // In case the node to delete is the head of the list
            if (prev == nullptr) {
                head = curr->next;
            } else {
                // skip the current node to link the chain together
                prev->next = curr->next;
            }

            delete curr->data; // free memory space dynamically
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    std::cout << "Book '" << title << "' not found in inventory.\n";
}

// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    Node* curr = head;

    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }

    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* curr = head;

    while (curr != nullptr) {
        if (curr->data->getTitle() == title) {
            return curr->data;
        }
        curr = curr->next;
    }

    return nullptr;
}