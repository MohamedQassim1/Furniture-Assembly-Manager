#ifndef QUEUE_H
#define QUEUE_H

#include "FurnitureRequest.h"

// MEMBER 3: Implement Queue AND Algorithms in this file only.
// Queue stores request IDs (not full FurnitureRequest objects).
class Queue {
private:
    int* items;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    explicit Queue(int capacity = 100);
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool enqueue(int requestId);
    bool dequeue(int& requestId);
    bool front(int& requestId) const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    void display() const;
};

class Algorithms {
public:
    static FurnitureRequest* linearSearch(
        FurnitureRequest** requests, int size, int requestId);

    static void insertionSortByQuantity(
        FurnitureRequest** requests, int size);
};

// Add Queue and Algorithms method implementations below, in this same file.

#endif
