#pragma once
#include <string>
#include <ostream>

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

inline const char* statusText(Status status) {
    switch (status) {
        case Status::Pending: return "PENDING";
        case Status::Completed: return "COMPLETED";
        case Status::Cancelled: return "CANCELLED";
    }
    return "Unknown";
}

inline void printRequest(const Request& r, std::ostream& out) {
    out << "ID: " << r.id << " | Customer: " << r.customerName
        << " | Furniture: " << r.furnitureName
        << " | Time: " << r.estimatedMinutes << " min"
        << " | Status: " << statusText(r.status) << '\n';
}

inline void printComponent(const Component& c, std::ostream& out) {
    out << "Request: " << c.requestId << " | Component: " << c.componentId
        << " | Name: " << c.name << " | Required: " << c.requiredQuantity
        << " | Available: " << c.availableQuantity << '\n';
}

inline std::string trimName(const std::string& name) {
    std::size_t first = name.find_first_not_of(" \t\r\n\f\v");
    if (first == std::string::npos) return "";
    return name.substr(first, name.find_last_not_of(" \t\r\n\f\v") - first + 1);
}

inline bool validName(const std::string& name) {
    return !name.empty() && name.size() <= 100;
}

inline bool validComponentFields(const Component& c) {
    return c.requestId > 0 && c.componentId > 0 &&
           validName(c.name) &&
           c.requiredQuantity >= 1 && c.requiredQuantity <= 10000 &&
           c.availableQuantity >= 0 && c.availableQuantity <= 10000;
}
