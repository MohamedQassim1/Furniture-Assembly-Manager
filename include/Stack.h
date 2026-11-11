#ifndef STACK_H
#define STACK_H

#include "FurnitureRequest.h"

// MEMBER 2: Implement this entire class in this file only.
// Stack stores before/after snapshots for the supported Undo operation.
struct UndoAction {
    FurnitureRequest before;
    FurnitureRequest after;
};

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
    Stack();
    ~Stack();

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool push(const UndoAction& action);
    bool pop(UndoAction& action);
    bool peek(UndoAction& action) const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};

// Add all Stack method implementations below, inside this same file.

#endif
