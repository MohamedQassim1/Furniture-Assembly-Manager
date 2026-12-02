#pragma once
#include <ostream>

class Stack {
private:
    struct Node { int id; Node* next; };
    Node* topNode = nullptr;
    int count = 0;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    ~Stack() {
        int id;
        while (pop(id)) {}
    }

    bool push(int id) {
        if (id <= 0) return false;
        Node* node = new Node{id, topNode};
        topNode = node;
        ++count;
        return true;
    }

    bool pop(int& out) {
        if (!topNode) return false;
        Node* temp = topNode;
        out = temp->id;
        topNode = temp->next;
        delete temp;
        --count;
        return true;
    }

    bool peek(int& out) const {
        if (!topNode) return false;
        out = topNode->id;
        return true;
    }

    // Remove by ID (LIFO preserved)
    bool remove(int id) {
        if (!topNode) return false;
        if (topNode->id == id) {
            int removed;
            return pop(removed);
        }
        Node* current = topNode;
        while (current->next && current->next->id != id)
            current = current->next;
        if (!current->next) return false;
        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        --count;
        return true;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }

    void display(std::ostream& out) const {
        if (isEmpty()) out << "EMPTY\n";
        for (Node* p = topNode; p; p = p->next)
            out << p->id << '\n';
    }
};
