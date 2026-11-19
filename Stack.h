// Owner: Stack & Sorting. Keep public signatures unchanged.
#pragma once
#include <iosfwd>
#include "Models.h"

class Stack {
public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    bool push(int id);
    bool pop(int& out);
    bool peek(int& out) const;
    bool remove(int id);
    bool isEmpty() const;
    int size() const;
    void display(std::ostream& out) const;
private:
    struct Node { int id; Node* next = nullptr; };
    Node* topNode = nullptr;
    int count = 0;
};
