#ifndef QUEUE_H
#define QUEUE_H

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

#endif