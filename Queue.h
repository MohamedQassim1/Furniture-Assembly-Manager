#pragma once
#include <ostream>

class Queue {
    struct Node { int id; Node* next; };
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;
    int count = 0;

    void unlink(Node* p, Node* prev) {
        if (prev) prev->next = p->next;
        else frontNode = p->next;
        if (p == rearNode) rearNode = prev;
        delete p;
        --count;
    }

public:
    Queue() = default;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    ~Queue() {
        while (frontNode) unlink(frontNode, nullptr);
    }

    bool enqueue(int id) {
        if (id <= 0) return false;
        Node* node = new Node{id, nullptr};
        if (rearNode) rearNode->next = node;
        else frontNode = node;
        rearNode = node;
        ++count;
        return true;
    }

    bool dequeue(int& out) {
        if (!front(out)) return false;
        unlink(frontNode, nullptr);
        return true;
    }

    bool front(int& out) const {
        if (!frontNode) return false;
        out = frontNode->id;
        return true;
    }

    // Remove by ID (FIFO preserved)
    bool remove(int id) {
        Node* prev = nullptr;
        for (Node* p = frontNode; p; p = p->next) {
            if (p->id == id) {
                unlink(p, prev);
                return true;
            }
            prev = p;
        }
        return false;
    }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void display(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        for (Node* p = frontNode; p; p = p->next)
            out << p->id << '\n';
    }
};
