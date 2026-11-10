#ifndef FURNITURE_REQUEST_H
#define FURNITURE_REQUEST_H

#include <string>

enum class RequestStatus {
    Pending,
    InProgress,
    Completed,
    Cancelled
};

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

#endif