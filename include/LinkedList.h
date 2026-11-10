#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "FurnitureRequest.h"
#include <iostream>

// MEMBER 3: Implement the Linked List completely in this file.
// This list OWNS the FurnitureRequest records. Do not use std::list.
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
    LinkedList() : head(nullptr), count(0) {}

    ~LinkedList() {
        // TODO: Delete every node.
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool insert(const FurnitureRequest& request) {
        // TODO: Insert a new record; reject duplicate requestId.
        (void)request;
        return false;
    }

    bool remove(int requestId) {
        // TODO: Remove by ID and delete the owned node.
        (void)requestId;
        return false;
    }

    FurnitureRequest* search(int requestId) {
        // TODO: Return pointer to stored record, or nullptr.
        (void)requestId;
        return nullptr;
    }

    bool update(const FurnitureRequest& request) {
        // TODO: Update matching record; do not change its requestId or status here.
        (void)request;
        return false;
    }

    void display() const {
        // TODO: Display all records.
    }

    int size() const { return count; }
    bool isEmpty() const { return head == nullptr; }

    int countByStatus(RequestStatus status) const {
        // TODO: Count records whose status matches the argument.
        (void)status;
        return 0;
    }

    int copyToArray(FurnitureRequest** arr, int capacity) const {
        // TODO: Copy pointers to stored records; do not copy or delete records.
        (void)arr;
        (void)capacity;
        return 0;
    }
};

#endif // LINKED_LIST_H
