#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "FurnitureRequest.h"

// Owns the request records. Other structures must not delete these records.
class LinkedList {
private:
    struct Node {
        FurnitureRequest data;
        Node* next;

        explicit Node(const FurnitureRequest& request);
    };

    Node* head;
    int count;

public:
    LinkedList();
    ~LinkedList();

    // Nodes own their data, so copying the list is intentionally disabled.
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    bool insert(const FurnitureRequest& request);
    bool remove(int requestId);

    // The returned pointer is non-owning and is valid only while the record exists.
    FurnitureRequest* search(int requestId);
    bool update(const FurnitureRequest& request);

    void display() const;

    int size() const;
    bool isEmpty() const;
    int countByStatus(RequestStatus status) const;

    // Copies pointers to existing records into a caller-provided array.
    // Returns the number of pointers copied (never more than capacity).
    int copyToArray(FurnitureRequest** arr, int capacity) const;
};

#endif // LINKED_LIST_H
