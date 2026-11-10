#ifndef FURNITURE_MANAGER_H
#define FURNITURE_MANAGER_H

#include "FurnitureRequest.h"
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"

// Coordinates the data structures and enforces the request workflow.
class FurnitureManager {
private:
    LinkedList requests;       // Main owner of all request records.
    BST requestIndex;          // Secondary index by request ID (non-owning pointers).
    Queue pendingQueue;        // IDs waiting to be scheduled (FIFO).
    Stack undoStack;           // Previous values for update operations.

    int nextRequestId;

public:
    FurnitureManager();

    // Request Management
    // The manager assigns the ID and initial Pending status when adding a request.
    bool addRequest(const FurnitureRequest& request);
    bool deleteRequest(int requestId);

    // Updates customer/furniture details. ID and workflow status are preserved.
    bool updateRequest(const FurnitureRequest& request);

    // The returned pointer is non-owning; do not store it after deleting the request.
    FurnitureRequest* searchRequest(int requestId);

    // Workflow: Pending -> InProgress -> Completed. Cancellation is terminal.
    bool scheduleNextRequest();
    bool completeRequest(int requestId);
    bool cancelRequest(int requestId);

    // Undo is limited to the most recent supported update operation.
    bool undoLastOperation();

    // Display Operations
    void displayAllRequests() const;
    void displayPendingRequests() const;
    void displaySortedByQuantity() const;
    void displayStatistics() const;
};

#endif // FURNITURE_MANAGER_H
