#ifndef BST_H
#define BST_H

#include "FurnitureRequest.h"

// Indexes requests by requestId. The BST owns its nodes, NOT the request records.
// The LinkedList remains the owner of every FurnitureRequest object.
class BST {
private:
    struct Node {
        FurnitureRequest* data; // Non-owning pointer to a record in LinkedList.
        Node* left;
        Node* right;

        explicit Node(FurnitureRequest* request);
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

    // Insert rejects null pointers and duplicate request IDs.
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

#endif // BST_H
