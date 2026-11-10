#include <iostream>
#include <limits>
#include <string>
#include "FurnitureManager.h"

using namespace std;

namespace {
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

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
