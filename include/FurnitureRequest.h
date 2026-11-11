#ifndef FURNITURE_REQUEST_H
#define FURNITURE_REQUEST_H

#include <string>

// The current stage of a furniture assembly request.
enum class RequestStatus {
    Pending,
    InProgress,
    Completed,
    Cancelled
};

// A single customer request. LinkedList stores the actual records.
struct FurnitureRequest {
<<<<<<< HEAD
    int requestId = 0;
    std::string customerName;
    std::string phone;
    std::string furnitureType;
    int quantity = 0;
=======
    int requestId = 0;                 // Assigned by FurnitureManager; must stay unique.
    std::string customerName;
    std::string phone;
    std::string furnitureType;
    int quantity = 1;
>>>>>>> origin/main
    std::string address;
    std::string notes;
    RequestStatus status = RequestStatus::Pending;
};

<<<<<<< HEAD
#endif
=======
// Keeps status messages consistent across the menu and display functions.
inline const char* requestStatusToString(RequestStatus status) {
    switch (status) {
        case RequestStatus::Pending:    return "Pending";
        case RequestStatus::InProgress: return "In Progress";
        case RequestStatus::Completed:  return "Completed";
        case RequestStatus::Cancelled:  return "Cancelled";
        default:                        return "Unknown";
    }
}

#endif // FURNITURE_REQUEST_H
>>>>>>> origin/main
