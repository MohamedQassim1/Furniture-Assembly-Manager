#pragma once
#include <string>

// Identifies the current state of an assembly request.
enum class Status { Pending, Completed, Cancelled };

// Stores the information shared across request operations.
struct Request {
    int id;
    std::string customerName;
    std::string furnitureName;
    int estimatedMinutes;
    Status status = Status::Pending;
};

// Stores a furniture component and its available quantity.
struct Component {
    int requestId;
    int componentId;
    std::string name;
    int requiredQuantity;
    int availableQuantity;
};
