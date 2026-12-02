#pragma once
#include <ostream>

class Queue {
private:
    struct Node { int id; Node* next; };
    Node* frontNode = nullptr;
    Node* rearNode = nullptr;
    int count = 0;

public:
    Queue() = default;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    ~Queue() {
        int id;
        while (dequeue(id)) {}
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
        if (!frontNode) return false;
        Node* temp = frontNode;
        out = temp->id;
        frontNode = temp->next;
        // Reset rear when empty
        if (!frontNode) rearNode = nullptr;
        delete temp;
        --count;
        return true;
    }

    bool front(int& out) const {
        if (!frontNode) return false;
        out = frontNode->id;
        return true;
    }

    // Remove by ID (FIFO preserved)
    bool remove(int id) {
        if (!frontNode) return false;
        if (frontNode->id == id) {
            int removed;
            return dequeue(removed);
        }
        Node* p = frontNode;
        while (p->next && p->next->id != id) p = p->next;
        if (!p->next) return false;
        Node* temp = p->next;
        p->next = temp->next;
        if (temp == rearNode) rearNode = p;
        delete temp;
        --count;
        return true;
    }

    bool isEmpty() const { return frontNode == nullptr; }
    int size() const { return count; }

    void display(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        for (Node* p = frontNode; p; p = p->next)
            out << p->id << '\n';
    }
};
