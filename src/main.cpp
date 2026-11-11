<<<<<<< HEAD
=======
#include <iostream>
#include <limits>
#include <string>
>>>>>>> origin/main
#include "FurnitureManager.h"
#include <iostream>

<<<<<<< HEAD
int main() {
    FurnitureManager manager;
    int choice = -1;

    do {
        std::cout << "\n===== Furniture Assembly Request Manager =====\n";
        std::cout << "1. Add request\n";
        std::cout << "2. Delete request\n";
        std::cout << "3. Update request\n";
        std::cout << "4. Search request by ID\n";
        std::cout << "5. Schedule next pending request (FIFO)\n";
        std::cout << "6. Complete request\n";
        std::cout << "7. Cancel request\n";
        std::cout << "8. Undo last supported update\n";
        std::cout << "9. Display all requests\n";
        std::cout << "10. Display pending requests\n";
        std::cout << "11. Display statistics\n";
        std::cout << "12. Display requests sorted by quantity\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Enter a number from 0 to 12.\n";
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1: {
            FurnitureRequest request;
            std::cin.ignore(10000, '\n');
            std::cout << "Customer name: ";
            std::getline(std::cin, request.customerName);
            std::cout << "Phone: ";
            std::getline(std::cin, request.phone);
            std::cout << "Furniture type: ";
            std::getline(std::cin, request.furnitureType);
            std::cout << "Quantity: ";
            std::cin >> request.quantity;
            std::cin.ignore(10000, '\n');
            std::cout << "Address: ";
            std::getline(std::cin, request.address);
            std::cout << "Notes: ";
            std::getline(std::cin, request.notes);
            request.status = RequestStatus::Pending;
            if (manager.addRequest(request)) std::cout << "Request added.\n";
            else std::cout << "Could not add request.\n";
            break;
        }
        case 2: {
            int id;
            std::cout << "Request ID: ";
            std::cin >> id;
            std::cout << (manager.deleteRequest(id) ? "Request deleted.\n" : "Request not found.\n");
            break;
        }
        case 3: {
            int id;
            std::cout << "Request ID to update: ";
            std::cin >> id;
            FurnitureRequest* current = manager.searchRequest(id);
            if (!current) {
                std::cout << "Request not found.\n";
                break;
            }
            FurnitureRequest updated = *current;
            std::cin.ignore(10000, '\n');
            std::cout << "New customer name: ";
            std::getline(std::cin, updated.customerName);
            std::cout << "New phone: ";
            std::getline(std::cin, updated.phone);
            std::cout << "New furniture type: ";
            std::getline(std::cin, updated.furnitureType);
            std::cout << "New quantity: ";
            std::cin >> updated.quantity;
            std::cin.ignore(10000, '\n');
            std::cout << "New address: ";
            std::getline(std::cin, updated.address);
            std::cout << "New notes: ";
            std::getline(std::cin, updated.notes);
            std::cout << (manager.updateRequest(updated) ? "Request updated.\n" : "Update failed.\n");
            break;
        }
        case 4: {
            int id;
            std::cout << "Request ID: ";
            std::cin >> id;
            FurnitureRequest* request = manager.searchRequest(id);
            if (request) {
                std::cout << "ID: " << request->requestId
                          << " | Customer: " << request->customerName
                          << " | Furniture: " << request->furnitureType
                          << " | Quantity: " << request->quantity << '\n';
            } else std::cout << "Request not found.\n";
            break;
        }
        case 5:
            std::cout << (manager.scheduleNextRequest() ? "Next request scheduled.\n" : "No pending request available.\n");
            break;
        case 6: {
            int id;
            std::cout << "Request ID: ";
            std::cin >> id;
            std::cout << (manager.completeRequest(id) ? "Request completed.\n" : "Could not complete request.\n");
            break;
        }
        case 7: {
            int id;
            std::cout << "Request ID: ";
            std::cin >> id;
            std::cout << (manager.cancelRequest(id) ? "Request cancelled.\n" : "Could not cancel request.\n");
            break;
        }
        case 8:
            std::cout << (manager.undoLastOperation() ? "Last supported update undone.\n" : "Nothing to undo.\n");
            break;
        case 9: manager.displayAllRequests(); break;
        case 10: manager.displayPendingRequests(); break;
        case 11: manager.displayStatistics(); break;
        case 12: manager.displaySortedByQuantity(); break;
        case 0: std::cout << "Goodbye.\n"; break;
        default: std::cout << "Invalid choice. Enter a number from 0 to 12.\n";
        }
    } while (choice != 0);
=======
namespace {
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
>>>>>>> origin/main

    int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                clearInput();
                return value;
            }
            cout << "Invalid input. Please enter a number.\n";
            clearInput();
        }
    }

    string readText(const string& prompt) {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    FurnitureRequest readRequestDetails() {
        FurnitureRequest request{};
        request.customerName = readText("Customer name: ");
        request.phone = readText("Phone: ");
        request.furnitureType = readText("Furniture type: ");
        request.quantity = readInt("Quantity: ");
        while (request.quantity <= 0) {
            cout << "Quantity must be greater than zero.\n";
            request.quantity = readInt("Quantity: ");
        }
        request.address = readText("Address: ");
        request.notes = readText("Notes: ");
        return request;
    }

    void displayMenu() {
        cout << "\n========== FURNITURE ASSEMBLY MANAGER =========="
             << "\n1. Add request"
             << "\n2. Delete request"
             << "\n3. Update request details"
             << "\n4. Search request by ID"
             << "\n5. Schedule next pending request (oldest first)"
             << "\n6. Complete request"
             << "\n7. Cancel request"
             << "\n8. Undo last update"
             << "\n9. Display all requests"
             << "\n10. Display pending requests"
             << "\n11. Display statistics"
             << "\n12. Display requests sorted by quantity (smallest first)"
             << "\n0. Exit"
             << "\n================================================\n";
    }
}

int main() {
    FurnitureManager manager;
    int choice;

    do {
        displayMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                FurnitureRequest request = readRequestDetails();
                if (manager.addRequest(request))
                    cout << "Request added successfully.\n";
                else
                    cout << "Could not add the request.\n";
                break;
            }
            case 2: {
                int id = readInt("Request ID to delete: ");
                cout << (manager.deleteRequest(id) ? "Request deleted.\n" : "Request not found or could not be deleted.\n");
                break;
            }
            case 3: {
                int id = readInt("Request ID to update: ");
                FurnitureRequest request = readRequestDetails();
                request.requestId = id;
                cout << (manager.updateRequest(request) ? "Request updated.\n" : "Request not found or could not be updated.\n");
                break;
            }
            case 4: {
                int id = readInt("Request ID to search: ");
                FurnitureRequest* request = manager.searchRequest(id);
                if (request) {
                    cout << "ID: " << request->requestId
                         << " | Customer: " << request->customerName
                         << " | Phone: " << request->phone
                         << " | Furniture: " << request->furnitureType
                         << " | Quantity: " << request->quantity
                         << " | Address: " << request->address
                         << " | Notes: " << request->notes << '\n';
                } else {
                    cout << "Request not found.\n";
                }
                break;
            }
            case 5:
                cout << (manager.scheduleNextRequest() ? "Next pending request scheduled.\n" : "No pending request could be scheduled.\n");
                break;
            case 6: {
                int id = readInt("Request ID to complete: ");
                cout << (manager.completeRequest(id) ? "Request completed.\n" : "Request not found or cannot be completed.\n");
                break;
            }
            case 7: {
                int id = readInt("Request ID to cancel: ");
                cout << (manager.cancelRequest(id) ? "Request cancelled.\n" : "Request not found or cannot be cancelled.\n");
                break;
            }
            case 8:
                cout << (manager.undoLastOperation() ? "Last update undone.\n" : "There is no update to undo.\n");
                break;
            case 9:
                manager.displayAllRequests();
                break;
            case 10:
                manager.displayPendingRequests();
                break;
            case 11:
                manager.displayStatistics();
                break;
            case 12:
                manager.displaySortedByQuantity();
                break;
            case 0:
                cout << "Exiting Furniture Assembly Manager.\n";
                break;
            default:
                cout << "Invalid menu choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
