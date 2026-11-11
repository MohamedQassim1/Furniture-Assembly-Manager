#ifndef FURNITURE_REQUEST_H
#define FURNITURE_REQUEST_H

#include <string>

// Shared request status. Keep these values consistent across the project.
enum RequestStatus {
    Pending,
    InProgress,
    Completed,
    Cancelled
};

// Shared data for one furniture assembly request.
// This file defines data only; it does not implement any data structure.
struct FurnitureRequest {
    int requestId;
    std::string customerName;
    std::string phone;
    std::string furnitureType;
    int quantity;
    std::string address;
    std::string notes;
    RequestStatus status;
};

#endif // FURNITURE_REQUEST_H
