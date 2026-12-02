#pragma once
#include "Models.h"

class LinkedList {
private:
    struct Node { Component data; Node* next; };
    Node* head = nullptr;
    int count = 0;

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
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool insert(const Component& component) {
        Component c = component;
        c.name = trimName(c.name);
        if (!validComponentFields(c)) return false;
        if (find(component.requestId, component.componentId)) return false;
        Node* node = new Node{c, head};
        head = node;
        ++count;
        return true;
    }

    bool remove(int requestId, int componentId) {
        Node* p = head;
        Node* prev = nullptr;
        while (p) {
            if (p->data.requestId == requestId &&
                p->data.componentId == componentId) {
                if (prev) prev->next = p->next;
                else head = p->next;
                delete p;
                --count;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }

    bool search(int requestId, int componentId, Component& out) const {
        Node* p = find(requestId, componentId);
        if (!p) return false;
        out = p->data;
        return true;
    }

    bool update(const Component& component) {
        Component c = component;
        c.name = trimName(c.name);
        if (!validComponentFields(c)) return false;
        Node* p = find(component.requestId, component.componentId);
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
            if (p->data.requestId == requestId) {
                Node* temp = p;
                p = p->next;
                if (prev) prev->next = p;
                else head = p;
                delete temp;
                --count;
                ++removed;
            } else {
                prev = p;
                p = p->next;
            }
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
