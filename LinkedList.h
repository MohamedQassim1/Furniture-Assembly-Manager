// Owner: Linked List. Keep public signatures unchanged.
#pragma once
#include <iosfwd>
#include "Models.h"

class LinkedList {
public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    bool insert(const Component& component);
    bool remove(int requestId, int componentId);
    bool search(int requestId, int componentId,
                Component& out) const;
    bool update(const Component& component);
    int removeByRequest(int requestId);
    bool isReady(int requestId) const;
    bool isEmpty() const;
    int size() const;
    void displayByRequest(int requestId, std::ostream& out) const;
private:
    struct Node { Component data; Node* next = nullptr; };
    Node* head = nullptr;
    int count = 0;
};
