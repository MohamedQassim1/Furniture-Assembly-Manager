#include <iostream>
#include "FurnitureManager.h"

using namespace std;

int main() {
    int choice;

    cout << "====================================\n";
    cout << "   FURNITURE ASSEMBLY MANAGER\n";
    cout << "====================================\n";

    cout << "1. Add Request\n";
    cout << "2. Display All Requests\n";
    cout << "3. Search Request\n";
    cout << "4. Exit\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "Add Request selected.\n";
            break;

        case 2:
            cout << "Display Requests selected.\n";
            break;

        case 3:
            cout << "Search Request selected.\n";
            break;

        case 4:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice!\n";
    }

    return 0;
}