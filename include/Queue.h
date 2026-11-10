#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>

// MEMBER 2: Implement the circular-array Queue completely in this file.
// Store request IDs only; do not use std::queue.
class Queue {
private:
    int* items;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    explicit Queue(int queueCapacity = 100)
        : items(nullptr), capacity(queueCapacity > 0 ? queueCapacity : 100),
          frontIndex(0), rearIndex(-1), count(0) {
        // TODO: Allocate the array with the chosen capacity.
    }

    ~Queue() {
        // TODO: Release the dynamically allocated array.
    }

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool enqueue(int requestId) {
        // TODO: Reject full queue; insert using circular indexing.
        (void)requestId;
        return false;
    }

    bool dequeue(int& requestId) {
        // TODO: Reject empty queue; remove front item using circular indexing.
        (void)requestId;
        return false;
    }

    bool front(int& requestId) const {
        // TODO: Read front without removing it; reject empty queue.
        (void)requestId;
        return false;
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    void display() const {
        // TODO: Display IDs in FIFO order without changing the queue.
    }
};

#endif // QUEUE_H
