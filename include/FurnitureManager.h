#ifndef FURNITURE_MANAGER_H
#define FURNITURE_MANAGER_H

#include "FurnitureRequest.h"
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"

// Shared interface: do not change these signatures without team agreement.
// MEMBER 1 (LEADER): implement the integration/business logic in src/FurnitureManager.cpp.
class FurnitureManager {
private:
    LinkedList requests;
    BST requestIndex;
    Queue pendingQueue;
    Stack undoStack;
    int nextRequestId;

public:
    FurnitureManager();

    bool addRequest(const FurnitureRequest& request);
    bool deleteRequest(int requestId);
    bool updateRequest(const FurnitureRequest& request);
    FurnitureRequest* searchRequest(int requestId);

    bool scheduleNextRequest();
    bool completeRequest(int requestId);
    bool cancelRequest(int requestId);
    bool undoLastOperation();

    void displayAllRequests() const;
    void displayPendingRequests() const;
    void displayStatistics() const;
    void displaySortedByQuantity() const;
};

#endif
