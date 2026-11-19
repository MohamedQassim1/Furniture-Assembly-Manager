// Owner: System Integration
#include "AssemblySystem.h"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

int main() {
    AssemblySystem system;
    std::string line;
    while (true) {
        std::cout << R"MENU(
=== FURNITURE ASSEMBLY REQUEST MANAGER ===
 1. Add request           2. Update request
 3. Search request        4. Cancel request
 5. Delete request        6. Show all requests (inorder)
 7. Show BST preorder     8. Add component
 9. Update component     10. Remove component
11. Search component     12. Show components
13. Show waiting queue   14. View next request
15. Complete next        16. Show completion history
17. View latest          18. Remove latest history entry
19. Show sorted requests 20. Show counts / empty states
 0. Exit
Choice: )MENU";
        if (!std::getline(std::cin, line)) break;
        std::istringstream input(line);
        int choice;
        char extra;
        if (!(input >> choice) || (input >> extra) || choice < 0 || choice > 20) {
            std::cout << "ERROR: Invalid choice.\n";
            continue;
        }
        if (choice == 0) break;
        // TODO: Connect each menu option to AssemblySystem and validate inputs.
        switch (choice) {
            case 1: // TODO: implement option 1
                break;
            case 2: // TODO: implement option 2
                break;
            case 3: // TODO: implement option 3
                break;
            case 4: // TODO: implement option 4
                break;
            case 5: // TODO: implement option 5
                break;
            case 6: // TODO: implement option 6
                break;
            case 7: // TODO: implement option 7
                break;
            case 8: // TODO: implement option 8
                break;
            case 9: // TODO: implement option 9
                break;
            case 10: // TODO: implement option 10
                break;
            case 11: // TODO: implement option 11
                break;
            case 12: // TODO: implement option 12
                break;
            case 13: // TODO: implement option 13
                break;
            case 14: // TODO: implement option 14
                break;
            case 15: // TODO: implement option 15
                break;
            case 16: // TODO: implement option 16
                break;
            case 17: // TODO: implement option 17
                break;
            case 18: // TODO: implement option 18
                break;
            case 19: // TODO: implement option 19
                break;
            case 20: // TODO: implement option 20
                break;
        }
        std::cout << "TODO: Menu operation not implemented.\n";
    }
    return 0;
}
