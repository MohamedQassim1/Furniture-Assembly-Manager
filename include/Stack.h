#ifndef STACK_H
#define STACK_H

#include "FurnitureRequest.h"

// Stores the old and new values for an update that can be undone.
struct UndoAction {
    FurnitureRequest before;
    FurnitureRequest after;
};

// A manually implemented linked stack. It owns its stack nodes.
class Stack {
private:
    struct Node {
        UndoAction action;
        Node* next;

        explicit Node(const UndoAction& undoAction);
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

#endif // STACK_H
