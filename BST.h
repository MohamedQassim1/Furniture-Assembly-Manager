#pragma once
#include "Models.h"

class BST {
private:
    struct Node { Request data; Node* left; Node* right; };
    Node* root = nullptr;
    int count = 0;

    Node* find(int id) const {
        Node* p = root;
        while (p && p->data.id != id)
            p = id < p->data.id ? p->left : p->right;
        return p;
    }

    // Recursive deletion
    static Node* deleteNode(Node* p, int id) {
        if (!p) return nullptr;

        if (id < p->data.id)
            p->left = deleteNode(p->left, id);
        else if (id > p->data.id)
            p->right = deleteNode(p->right, id);
        else {
            if (!p->left) {
                Node* child = p->right;
                delete p;
                return child;
            }
            if (!p->right) {
                Node* child = p->left;
                delete p;
                return child;
            }

            // Inorder successor
            Node* successor = p->right;
            while (successor->left) successor = successor->left;
            p->data = successor->data;
            p->right = deleteNode(p->right, successor->data.id);
        }
        return p;
    }

    static void clear(Node* p) {
        if (!p) return;
        clear(p->left);
        clear(p->right);
        delete p;
    }

    static void printInorder(Node* p, std::ostream& out) {
        if (!p) return;
        printInorder(p->left, out);
        printRequest(p->data, out);
        printInorder(p->right, out);
    }

    static void printPreorder(Node* p, std::ostream& out) {
        if (!p) return;
        printRequest(p->data, out);
        printPreorder(p->left, out);
        printPreorder(p->right, out);
    }

    // Bounded inorder copy
    static void exportNodes(Node* p, Request* out, int capacity, int& n) {
        if (!p || n >= capacity) return;
        exportNodes(p->left, out, capacity, n);
        if (n >= capacity) return;
        out[n++] = p->data;
        exportNodes(p->right, out, capacity, n);
    }

public:
    BST() = default;
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    ~BST() { clear(root); }

    bool insert(const Request& request) {
        if (request.id <= 0) return false;
        Node* parent = nullptr;
        Node* current = root;

        while (current) {
            parent = current;
            if (request.id == current->data.id) return false;
            if (request.id < current->data.id)
                current = current->left;
            else
                current = current->right;
        }

        Node* node = new Node{request, nullptr, nullptr};
        if (!parent) root = node;
        else if (request.id < parent->data.id) parent->left = node;
        else parent->right = node;
        ++count;
        return true;
    }

    bool remove(int id) {
        if (!find(id)) return false;
        root = deleteNode(root, id);
        --count;
        return true;
    }

    bool search(int id, Request& out) const {
        Node* p = find(id);
        if (!p) return false;
        out = p->data;
        return true;
    }

    bool update(const Request& request) {
        Node* p = find(request.id);
        if (!p) return false;
        p->data = request;
        return true;
    }

    bool isEmpty() const { return root == nullptr; }
    int size() const { return count; }

    void inorder(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        else printInorder(root, out);
    }

    void preorder(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        else printPreorder(root, out);
    }

    int exportRequests(Request* out, int capacity) const {
        if (!out || capacity <= 0) return 0;
        int n = 0;
        exportNodes(root, out, capacity, n);
        return n;
    }
};
