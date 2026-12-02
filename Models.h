#pragma once
#include <string>

enum class Status { Pending, Completed, Cancelled };

struct Request {
    int id;
    std::string customerName;
    std::string furnitureName;
    int estimatedMinutes;
    Status status = Status::Pending;
};

struct Component {
    int requestId;
    int componentId;
    std::string name;
    int requiredQuantity;
    int availableQuantity;
};
