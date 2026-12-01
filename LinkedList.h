#pragma once
#include <iosfwd>
#include "Models.h"

// Role 5: Stores components belonging to assembly requests.
class LinkedList {
public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // Register a furniture component for a request.
    bool insert(const Component& component);
    // Remove a component using its request ID and component ID.
    bool remove(int requestId, int componentId);
    // Look up one component.
    bool search(int requestId, int componentId, Component& out) const;
    // Update quantities or description for an existing component.
    bool update(const Component& component);
    // Delete all component records for a removed request.
    int removeByRequest(int requestId);
    // Confirm every required component exists in sufficient quantity.
    bool isReady(int requestId) const;
    // Report whether any component records exist.
    bool isEmpty() const;
    // Return the number of component records.
    int size() const;
    // Show only components belonging to the specified request.
    void displayByRequest(int requestId, std::ostream& out) const;

private:
    // Linked nodes allow components to be added and removed dynamically.
    struct Node { Component data; Node* next = nullptr; };
    Node* head = nullptr;
    int count = 0;
};
