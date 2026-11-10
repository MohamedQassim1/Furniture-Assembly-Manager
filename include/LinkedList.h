#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "FurnitureRequest.h"

class LinkedList {
private:
    struct Node {
        FurnitureRequest data;
        Node* next;

        Node(const FurnitureRequest& request);
    };

    Node* head;
    int count;

public:
int countByStatus(RequestStatus status) const;

void copyToArray(FurnitureRequest** arr, int capacity) const;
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
};

#endif