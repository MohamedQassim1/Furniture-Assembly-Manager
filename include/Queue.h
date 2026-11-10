#ifndef QUEUE_H
#define QUEUE_H

// A manually implemented circular queue that stores request IDs only.
// FurnitureManager checks each ID against the LinkedList before scheduling it.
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

#endif // QUEUE_H
