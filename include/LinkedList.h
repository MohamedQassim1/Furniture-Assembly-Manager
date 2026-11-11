#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "FurnitureRequest.h"

// MEMBER 4: Implement this entire class in this file only.
// LinkedList owns the FurnitureRequest records.
class LinkedList {
private:
    struct Node {
        FurnitureRequest data;
        Node* next;
        explicit Node(const FurnitureRequest& request) : data(request), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool insert(const FurnitureRequest& request);
    bool remove(int requestId);
    FurnitureRequest* search(int requestId);
    bool update(const FurnitureRequest& request);
    void display() const;
    int size() const;
    bool isEmpty() const;
    int countByStatus(RequestStatus status) const;
    int copyToArray(FurnitureRequest** destination, int capacity) const;
};

// Add all LinkedList method implementations below, in this same file.

#endif
