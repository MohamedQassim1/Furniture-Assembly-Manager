#ifndef BST_H
#define BST_H

#include "FurnitureRequest.h"
#include <iostream>

// MEMBER 4: Implement the Binary Search Tree completely in this file.
// Key is requestId. BST owns its tree nodes, NOT FurnitureRequest records.
class BST {
private:
    struct Node {
        FurnitureRequest* data; // Non-owning pointer into LinkedList.
        Node* left;
        Node* right;
        explicit Node(FurnitureRequest* request)
            : data(request), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertNode(Node* node, FurnitureRequest* request) {
        // TODO: Recursive insertion by requestId.
        (void)request;
        return node;
    }

    Node* removeNode(Node* node, int requestId) {
        // TODO: Recursive deletion; handle leaf, one-child, and two-child cases.
        (void)requestId;
        return node;
    }

    Node* searchNode(Node* node, int requestId) const {
        // TODO: Recursive search by requestId.
        (void)node;
        (void)requestId;
        return nullptr;
    }

    Node* findMinNode(Node* node) const {
        // TODO: Return node with smallest key in this subtree.
        return node;
    }

    Node* findMaxNode(Node* node) const {
        // TODO: Return node with largest key in this subtree.
        return node;
    }

    void inorderTraversal(Node* node) const {
        // TODO: Left, Root, Right.
        (void)node;
    }

    void preorderTraversal(Node* node) const {
        // TODO: Root, Left, Right.
        (void)node;
    }

    void postorderTraversal(Node* node) const {
        // TODO: Left, Right, Root.
        (void)node;
    }

    void destroyTree(Node* node) {
        // TODO: Delete BST nodes only; NEVER delete node->data.
        (void)node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroyTree(root); }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(FurnitureRequest* request) {
        // TODO: Reject nullptr and duplicate IDs; insert node.
        (void)request;
        return false;
    }

    FurnitureRequest* search(int requestId) const {
        Node* found = searchNode(root, requestId);
        return found ? found->data : nullptr;
    }

    bool remove(int requestId) {
        // TODO: Confirm key exists, then remove its tree node only.
        (void)requestId;
        return false;
    }

    void inorder() const { inorderTraversal(root); }
    void preorder() const { preorderTraversal(root); }
    void postorder() const { postorderTraversal(root); }

    FurnitureRequest* findMin() const {
        Node* node = findMinNode(root);
        return node ? node->data : nullptr;
    }

    FurnitureRequest* findMax() const {
        Node* node = findMaxNode(root);
        return node ? node->data : nullptr;
    }

    bool isEmpty() const { return root == nullptr; }
};

#endif // BST_H
