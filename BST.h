#pragma once
#include <iosfwd>
#include "Models.h"

// Role 2: Stores and searches requests by their unique IDs.
class BST {
public:
    BST();
    ~BST();
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // Add a new request; reject duplicate IDs.
    bool insert(const Request& request);
    // Delete a request by its ID.
    bool remove(int id);
    // Find a request without changing the tree.
    bool search(int id, Request& out) const;
    // Change data for an existing request without changing its ID.
    bool update(const Request& request);
    // Report whether the tree contains any requests.
    bool isEmpty() const;
    // Return the number of stored requests.
    int size() const;
    // Print requests in ascending ID order.
    void inorder(std::ostream& out) const;
    // Print requests in preorder traversal.
    void preorder(std::ostream& out) const;
    // Copy requests into a supplied array for sorting.
    int exportRequests(Request* out, int capacity) const;

private:
    // Each node owns one request and links to its children.
    struct Node { Request data; Node* left = nullptr; Node* right = nullptr; };
    Node* root = nullptr;
    int count = 0;
};
