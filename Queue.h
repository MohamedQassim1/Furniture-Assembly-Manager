// Owner: Queue. Keep public signatures unchanged.
#pragma once
#include <iosfwd>
#include "Models.h"

class Queue {
public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    bool enqueue(int id);
    bool dequeue(int& out);
    bool front(int& out) const;
    bool remove(int id);
    bool isEmpty() const;
    int size() const;
    void display(std::ostream& out) const;
private:
    struct Node { int id; Node* next = nullptr; };
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;
    int count = 0;
};
