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
    LinkedList requests;
    BST requestIndex;
    Queue pendingQueue;
    Stack undoStack;

    int nextRequestId;

public:
    FurnitureManager();

    // Request Management
    bool addRequest(const FurnitureRequest& request);
    bool deleteRequest(int requestId);
    bool updateRequest(const FurnitureRequest& request);

    FurnitureRequest* searchRequest(int requestId);

    // Workflow Operations
    bool scheduleNextRequest();
    bool completeRequest(int requestId);
    bool cancelRequest(int requestId);

    // Undo Operation
    bool undoLastOperation();

    // Display Operations
    void displayAllRequests() const;
    void displayPendingRequests() const;
    void displayStatistics() const;
    void displaySortedByQuantity() const;
};

#endif // FURNITURE_MANAGER_H