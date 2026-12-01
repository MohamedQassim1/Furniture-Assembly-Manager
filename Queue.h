#pragma once
#include <iosfwd>

// Role 3: Tracks pending request IDs in first-in, first-out order.
class Queue {
public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Add a request ID to the end of the waiting line.
    bool enqueue(int id);
    // Remove the oldest waiting request and return its ID.
    bool dequeue(int& out);
    // Read the oldest request ID without removing it.
    bool front(int& out) const;
    // Remove a cancelled request while preserving other IDs' order.
    bool remove(int id);
    // Report whether there are pending requests.
    bool isEmpty() const;
    // Return the number of waiting requests.
    int size() const;
    // Display request IDs in FIFO order.
    void display(std::ostream& out) const;

private:
    // Linked nodes preserve FIFO order without a fixed capacity.
    struct Node { int id; Node* next = nullptr; };
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;
    int count = 0;
};
