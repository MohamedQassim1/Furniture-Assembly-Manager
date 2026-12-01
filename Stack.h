#pragma once
#include <iosfwd>

// Role 4: Records completed request IDs in last-in, first-out order.
class Stack {
public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Record the latest completed request.
    bool push(int id);
    // Remove and return the latest completion-history entry.
    bool pop(int& out);
    // Read the latest completion without changing history.
    bool peek(int& out) const;
    // Remove a specific history entry without changing request status.
    bool remove(int id);
    // Report whether completion history is empty.
    bool isEmpty() const;
    // Return the number of history entries.
    int size() const;
    // Display completion history from newest to oldest.
    void display(std::ostream& out) const;

private:
    // The top node is the most recently completed request.
    struct Node { int id; Node* next = nullptr; };
    Node* topNode = nullptr;
    int count = 0;
};
