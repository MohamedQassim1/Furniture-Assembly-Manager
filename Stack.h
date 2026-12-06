#pragma once
#include <ostream>

class Stack {
    struct Node { int id; Node* next; };
    Node* topNode = nullptr;
    int count = 0;

    void unlink(Node* p, Node* prev) {
        if (prev) prev->next = p->next;
        else topNode = p->next;
        delete p;
        --count;
    }

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    ~Stack() {
        while (topNode) unlink(topNode, nullptr);
    }

    bool push(int id) {
        if (id <= 0) return false;
        topNode = new Node{id, topNode};
        ++count;
        return true;
    }

    bool pop(int& out) {
        if (!peek(out)) return false;
        unlink(topNode, nullptr);
        return true;
    }

    bool peek(int& out) const {
        if (!topNode) return false;
        out = topNode->id;
        return true;
    }

    // Remove by ID (LIFO preserved)
    bool remove(int id) {
        Node* prev = nullptr;
        for (Node* p = topNode; p; p = p->next) {
            if (p->id == id) {
                unlink(p, prev);
                return true;
            }
            prev = p;
        }
        return false;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }

    void display(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        for (Node* p = topNode; p; p = p->next)
            out << p->id << '\n';
    }
};
