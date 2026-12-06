#pragma once
#include "Models.h"

class LinkedList {
    struct Node { Component data; Node* next; };
    Node* head = nullptr;
    int count = 0;

    void unlink(Node* p, Node* prev) {
        if (prev) prev->next = p->next;
        else head = p->next;
        delete p;
        --count;
    }

    // Composite key: request ID + component ID
    Node* find(int requestId, int componentId) const {
        for (Node* p = head; p; p = p->next)
            if (p->data.requestId == requestId &&
                p->data.componentId == componentId) return p;
        return nullptr;
    }

public:
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() {
        while (head) unlink(head, nullptr);
    }

    bool insert(Component c) {
        c.name = trimName(c.name);
        if (!validComponentFields(c)) return false;
        if (find(c.requestId, c.componentId)) return false;
        head = new Node{c, head};
        ++count;
        return true;
    }

    bool remove(int requestId, int componentId) {
        Node* prev = nullptr;
        for (Node* p = head; p; p = p->next) {
            if (p->data.requestId == requestId &&
                p->data.componentId == componentId) {
                unlink(p, prev);
                return true;
            }
            prev = p;
        }
        return false;
    }

    bool search(int requestId, int componentId, Component& out) const {
        Node* p = find(requestId, componentId);
        if (!p) return false;
        out = p->data;
        return true;
    }

    bool update(Component c) {
        c.name = trimName(c.name);
        if (!validComponentFields(c)) return false;
        Node* p = find(c.requestId, c.componentId);
        if (!p) return false;
        p->data = c;
        return true;
    }

    // Request cleanup
    int removeByRequest(int requestId) {
        int removed = 0;
        Node* p = head;
        Node* prev = nullptr;
        while (p) {
            Node* next = p->next;
            if (p->data.requestId == requestId) {
                unlink(p, prev);
                ++removed;
            } else prev = p;
            p = next;
        }
        return removed;
    }

    // At least one component; no shortages
    bool isReady(int requestId) const {
        bool found = false;
        for (Node* p = head; p; p = p->next) {
            if (p->data.requestId == requestId) {
                found = true;
                if (p->data.availableQuantity < p->data.requiredQuantity)
                    return false;
            }
        }
        return found;
    }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void displayByRequest(int requestId, std::ostream& out) const {
        bool found = false;
        for (Node* p = head; p; p = p->next) {
            if (p->data.requestId == requestId) {
                printComponent(p->data, out);
                found = true;
            }
        }
        if (!found) out << "EMPTY\n";
    }
};
