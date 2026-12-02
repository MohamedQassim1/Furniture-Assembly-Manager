#include "AssemblySystem.h"
#include <iostream>
#include <sstream>

using namespace std;

// Strict integer input
bool readInt(const char* prompt, int& value) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return false;
    istringstream input(line);
    char extra;
    if (!(input >> value) || (input >> extra)) {
        cout << "ERROR: Invalid number.\n";
        return false;
    }
    return true;
}

bool readText(const char* prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin, value));
}

bool readRequest(Request& r) {
    return readInt("Request ID: ", r.id) &&
           readText("Customer name: ", r.customerName) &&
           readText("Furniture name: ", r.furnitureName) &&
           readInt("Estimated minutes: ", r.estimatedMinutes);
}

bool readComponent(Component& c) {
    return readInt("Request ID: ", c.requestId) &&
           readInt("Component ID: ", c.componentId) &&
           readText("Component name: ", c.name) &&
           readInt("Required quantity: ", c.requiredQuantity) &&
           readInt("Available quantity: ", c.availableQuantity);
}

void result(bool success) {
    cout << (success ? "OK: Operation successful.\n" : "ERROR: Check ID, values and status.\n");
}

void menu() {
    cout << "\n=== FURNITURE ASSEMBLY REQUEST MANAGER ===\n"
         << " 1. Add request           2. Update request\n"
         << " 3. Search request        4. Cancel request\n"
         << " 5. Delete request        6. Show all requests\n"
         << " 7. Show BST preorder     8. Add component\n"
         << " 9. Update component     10. Remove component\n"
         << "11. Search component     12. Show components\n"
         << "13. Show waiting queue   14. View next request\n"
         << "15. Complete next        16. Show completion history\n"
         << "17. View latest          18. Remove latest history entry\n"
         << "19. Show sorted requests 20. Show counts\n"
         << " 0. Exit\n";
}

int main() try {
    AssemblySystem system;
    while (true) {
        menu();
        int choice;
        if (!readInt("Choice: ", choice)) {
            if (!cin) break;
            continue;
        }
        if (choice == 0) break;
        Request r{};
        Component c{};
        int id, componentId;
        switch (choice) {
            case 1:
                if (readRequest(r)) result(system.addRequest(r));
                break;
            case 2:
                if (readRequest(r)) result(system.updateRequest(r));
                break;
            case 3:
                if (readInt("Request ID: ", id)) {
                    if (system.searchRequest(id, r)) printRequest(r, cout);
                    else cout << "Request not found.\n";
                }
                break;
            case 4:
                if (readInt("Request ID: ", id)) result(system.cancelRequest(id));
                break;
            case 5:
                if (readInt("Request ID: ", id)) {
                    if (!system.searchRequest(id, r))
                        cout << "Request not found.\n";
                    else if (r.status == Status::Pending)
                        cout << "ERROR: Cancel the pending request before deleting it.\n";
                    else result(system.deleteRequest(id));
                }
                break;
            case 6: system.showRequests(cout); break;
            case 7: system.showPreorder(cout); break;
            case 8:
                if (readComponent(c)) result(system.addComponent(c));
                break;
            case 9:
                if (readComponent(c)) result(system.updateComponent(c));
                break;
            case 10:
                if (readInt("Request ID: ", id) && readInt("Component ID: ", componentId))
                    result(system.removeComponent(id, componentId));
                break;
            case 11:
                if (readInt("Request ID: ", id) && readInt("Component ID: ", componentId)) {
                    if (system.searchComponent(id, componentId, c)) printComponent(c, cout);
                    else cout << "Component not found.\n";
                }
                break;
            case 12:
                if (readInt("Request ID: ", id)) system.showComponents(id, cout);
                break;
            case 13: system.showPending(cout); break;
            case 14:
                if (system.peekNext(id) && system.searchRequest(id, r)) printRequest(r, cout);
                else cout << "No waiting requests.\n";
                break;
            case 15:
                if (system.completeNext(id)) cout << "Completed request: " << id << '\n';
                else cout << "Cannot complete: queue empty or first request not ready.\n";
                break;
            case 16: system.showHistory(cout); break;
            case 17:
                if (system.peekLatestCompletion(id) && system.searchRequest(id, r)) printRequest(r, cout);
                else cout << "Completion history is empty.\n";
                break;
            case 18:
                if (system.popCompletionHistory(id)) cout << "Removed history entry: " << id << '\n';
                else cout << "Completion history is empty.\n";
                break;
            case 19: system.showSortedRequests(cout); break;
            case 20: system.showSummary(cout); break;
            default: cout << "Invalid menu choice.\n";
        }
        if (!cin) break;
    }
    return 0;
}
catch (const std::exception& e) {
    cerr << "ERROR: " << e.what() << '\n';
    return 1;
}
