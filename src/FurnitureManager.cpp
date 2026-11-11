#include "FurnitureManager.h"
<<<<<<< HEAD
#include <iostream>

// MEMBER 1 (LEADER): Implement FurnitureManager methods in this file only.
// Coordinate with members before changing any shared interface in FurnitureManager.h.

=======
#include "Algorithms.h"

#include <iostream>
#include <new>

FurnitureManager::FurnitureManager() : nextRequestId(1) {}

// Add the request to the linked list, BST index, and pending queue.
bool FurnitureManager::addRequest(const FurnitureRequest& input) {
    if (pendingQueue.isFull() || input.quantity <= 0) {
        return false;
    }

    FurnitureRequest request = input;
    request.requestId = nextRequestId;
    request.status = RequestStatus::Pending;

    if (!requests.insert(request)) {
        return false;
    }

    FurnitureRequest* storedRequest = requests.search(request.requestId);
    if (storedRequest == nullptr || !requestIndex.insert(storedRequest)) {
        requests.remove(request.requestId);
        return false;
    }

    if (!pendingQueue.enqueue(request.requestId)) {
        requestIndex.remove(request.requestId);
        requests.remove(request.requestId);
        return false;
    }

    ++nextRequestId;
    return true;
}

// Remove a request from the searchable records and the BST index.
bool FurnitureManager::deleteRequest(int requestId) {
    FurnitureRequest* request = requestIndex.search(requestId);

    if (request == nullptr || request->status == RequestStatus::InProgress) {
        return false;
    }

    requestIndex.remove(requestId);
    return requests.remove(requestId);
}

// Update customer and furniture details, while saving the old data for Undo.
bool FurnitureManager::updateRequest(const FurnitureRequest& input) {
    FurnitureRequest* currentRequest = requestIndex.search(input.requestId);

    if (currentRequest == nullptr || input.quantity <= 0 ||
        currentRequest->status == RequestStatus::Completed ||
        currentRequest->status == RequestStatus::Cancelled) {
        return false;
    }

    UndoAction action{*currentRequest, *currentRequest};
    action.after.customerName = input.customerName;
    action.after.phone = input.phone;
    action.after.furnitureType = input.furnitureType;
    action.after.quantity = input.quantity;
    action.after.address = input.address;
    action.after.notes = input.notes;

    if (!undoStack.push(action)) {
        return false;
    }

    *currentRequest = action.after;
    return true;
}

FurnitureRequest* FurnitureManager::searchRequest(int requestId) {
    return requestIndex.search(requestId);
}

// Serve the oldest pending request (First In, First Out).
bool FurnitureManager::scheduleNextRequest() {
    int requestId;

    while (pendingQueue.dequeue(requestId)) {
        FurnitureRequest* request = requestIndex.search(requestId);

        // Ignore IDs whose requests were deleted or cancelled earlier.
        if (request != nullptr && request->status == RequestStatus::Pending) {
            request->status = RequestStatus::InProgress;
            return true;
        }
    }

    return false;
}

bool FurnitureManager::completeRequest(int requestId) {
    FurnitureRequest* request = requestIndex.search(requestId);

    if (request == nullptr || request->status != RequestStatus::InProgress) {
        return false;
    }

    request->status = RequestStatus::Completed;
    return true;
}

bool FurnitureManager::cancelRequest(int requestId) {
    FurnitureRequest* request = requestIndex.search(requestId);

    if (request == nullptr ||
        (request->status != RequestStatus::Pending &&
         request->status != RequestStatus::InProgress)) {
        return false;
    }

    request->status = RequestStatus::Cancelled;
    return true;
}

// Undo restores the previous details of the last supported update.
bool FurnitureManager::undoLastOperation() {
    UndoAction action;

    if (!undoStack.pop(action)) {
        return false;
    }

    FurnitureRequest* request = requestIndex.search(action.before.requestId);
    if (request == nullptr) {
        return false;
    }

    *request = action.before;
    return true;
}

void FurnitureManager::displayAllRequests() const {
    requests.display();
}

void FurnitureManager::displayPendingRequests() const {
    const int capacity = requests.size();
    FurnitureRequest** requestArray = new (std::nothrow) FurnitureRequest*[capacity];

    if (requestArray == nullptr && capacity > 0) {
        std::cout << "Could not display requests: not enough memory.\n";
        return;
    }

    const int count = requests.copyToArray(requestArray, capacity);
    int displayedCount = 0;

    for (int i = 0; i < count; ++i) {
        if (requestArray[i]->status == RequestStatus::Pending) {
            std::cout << "ID: " << requestArray[i]->requestId
                      << " | Customer: " << requestArray[i]->customerName
                      << " | Furniture: " << requestArray[i]->furnitureType << '\n';
            ++displayedCount;
        }
    }

    if (displayedCount == 0) {
        std::cout << "No pending requests.\n";
    }

    delete[] requestArray;
}

void FurnitureManager::displayStatistics() const {
    std::cout << "Total requests: " << requests.size()
              << "\nPending: " << requests.countByStatus(RequestStatus::Pending)
              << "\nIn progress: " << requests.countByStatus(RequestStatus::InProgress)
              << "\nCompleted: " << requests.countByStatus(RequestStatus::Completed)
              << "\nCancelled: " << requests.countByStatus(RequestStatus::Cancelled)
              << '\n';
}

// Sort pointers in a temporary array; the original linked list stays unchanged.
void FurnitureManager::displaySortedByQuantity() const {
    const int capacity = requests.size();

    if (capacity == 0) {
        std::cout << "No requests to sort.\n";
        return;
    }

    FurnitureRequest** requestArray = new (std::nothrow) FurnitureRequest*[capacity];
    if (requestArray == nullptr) {
        std::cout << "Could not sort requests: not enough memory.\n";
        return;
    }

    const int count = requests.copyToArray(requestArray, capacity);
    Algorithms::insertionSortByQuantity(requestArray, count);

    for (int i = 0; i < count; ++i) {
        std::cout << "ID: " << requestArray[i]->requestId
                  << " | Quantity: " << requestArray[i]->quantity
                  << " | Customer: " << requestArray[i]->customerName << '\n';
    }

    delete[] requestArray;
}
>>>>>>> origin/main
