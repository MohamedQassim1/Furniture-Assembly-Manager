#ifndef BST_H
#define BST_H

#include "FurnitureRequest.h"

// MEMBER 5: Implement this entire class in this file only.
// BST indexes pointers owned by LinkedList. BST must NOT delete request records.
class BST {
private:
    struct Node {
        FurnitureRequest* data;
        Node* left;
        Node* right;
        explicit Node(FurnitureRequest* request)
            : data(request), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertNode(Node* node, FurnitureRequest* request);
    Node* removeNode(Node* node, int requestId);
    Node* searchNode(Node* node, int requestId) const;
    Node* findMinNode(Node* node) const;
    Node* findMaxNode(Node* node) const;
    void inorderTraversal(Node* node) const;
    void preorderTraversal(Node* node) const;
    void postorderTraversal(Node* node) const;
    void destroyTree(Node* node);

public:
    BST();
    ~BST();

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(FurnitureRequest* request);
    FurnitureRequest* search(int requestId) const;
    bool remove(int requestId);
    void inorder() const;
    void preorder() const;
    void postorder() const;
    FurnitureRequest* findMin() const;
    FurnitureRequest* findMax() const;
    bool isEmpty() const;
};

// Add all BST method implementations below, in this same file.

#endif
