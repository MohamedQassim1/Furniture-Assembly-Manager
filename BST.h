// Owner: BST. Keep public signatures unchanged.
#pragma once
#include <iosfwd>
#include "Models.h"

class BST {
public:
    BST();
    ~BST();
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    bool insert(const Request& request);
    bool remove(int id);
    bool search(int id, Request& out) const;
    bool update(const Request& request);
    bool isEmpty() const;
    int size() const;
    void inorder(std::ostream& out) const;
    void preorder(std::ostream& out) const;
    int exportRequests(Request* out, int capacity) const;
private:
    struct Node { Request data; Node* left = nullptr; Node* right = nullptr; };
    Node* root = nullptr;
    int count = 0;
};
