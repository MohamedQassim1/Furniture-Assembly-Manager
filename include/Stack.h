#ifndef STACK_H
#define STACK_H

#include "FurnitureRequest.h"

// Undo information for one supported update.
struct UndoAction {
    FurnitureRequest before;
    FurnitureRequest after;
};

// MEMBER 1: Implement the Stack completely in this file.
// Manual linked-node implementation; do not use std::stack.
class Stack {
private:
    struct Node {
        UndoAction action;
        Node* next;
        explicit Node(const UndoAction& value) : action(value), next(nullptr) {}
    };

    Node* topNode;
    int count;

public:
    Stack() : topNode(nullptr), count(0) {}

    ~Stack() {
        // TODO: Delete every node to avoid memory leaks.
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool push(const UndoAction& action) {
        // TODO: Allocate a node, link it at the top, update count.
        (void)action;
        return false;
    }

    bool pop(UndoAction& action) {
        // TODO: Return false if empty; otherwise copy, unlink, delete, decrement.
        (void)action;
        return false;
    }

    bool peek(UndoAction& action) const {
        // TODO: Copy top action without removing it; false if empty.
        (void)action;
        return false;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }

    void display() const {
        // TODO: Display stack actions from top to bottom.
    }
};

#endif // STACK_H
