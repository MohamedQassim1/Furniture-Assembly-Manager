#ifndef FURNITURE_MANAGER_H
#define FURNITURE_MANAGER_H

#include "FurnitureRequest.h"
#include "LinkedList.h"
#include "BST.h"
#include "Queue.h"
#include "Stack.h"

class FurnitureManager {
private:
    LinkedList requests;
    BST requestIndex;
    Queue pendingQueue;
    Stack undoStack;

    int nextRequestId;

public:
void displaySortedByQuantity() const;
void displaySortedByQuantity() const;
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
    
    void displayAllRequests() const;
    void displayPendingRequests() const;
    void displayStatistics() const;
};

#endif