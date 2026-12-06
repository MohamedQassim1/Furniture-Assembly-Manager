#pragma once
#include "Models.h"

class BST {
    struct Node { Request data; Node* left; Node* right; };
    Node* root = nullptr;
    int count = 0;

    Node* find(int id) const {
        Node* p = root;
        while (p && p->data.id != id)
            p = id < p->data.id ? p->left : p->right;
        return p;
    }

    // Insert through a reference to the actual child pointer.
    static bool insertNode(Node*& p, const Request& r) {
        if (!p) {
            p = new Node{r, nullptr, nullptr};
            return true;
        }
        if (r.id == p->data.id) return false;
        if (r.id < p->data.id) return insertNode(p->left, r);
        return insertNode(p->right, r);
    }

    // Recursive deletion
    static Node* deleteNode(Node* p, int id) {
        if (!p) return nullptr;

        if (id < p->data.id)
            p->left = deleteNode(p->left, id);
        else if (id > p->data.id)
            p->right = deleteNode(p->right, id);
        else {
            if (!p->left || !p->right) {
                Node* child = p->left ? p->left : p->right;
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

    static void printTree(Node* p, std::ostream& out, bool preorder) {
        if (!p) return;
        if (preorder) printRequest(p->data, out);
        printTree(p->left, out, preorder);
        if (!preorder) printRequest(p->data, out);
        printTree(p->right, out, preorder);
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
        if (request.id <= 0 || !insertNode(root, request)) return false;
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
        else printTree(root, out, false);
    }

    void preorder(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        else printTree(root, out, true);
    }

    int exportRequests(Request* out, int capacity) const {
        if (!out || capacity <= 0) return 0;
        int n = 0;
        exportNodes(root, out, capacity, n);
        return n;
    }
};
