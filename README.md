# Furniture Assembly Request Manager (CS212)

A C++ console project for managing furniture assembly requests.

## Team files (one implementation file per member)

| Member | Responsibility | The only file they implement |
|---|---|---|
| Member 1 – Leader Member / System Manager | Integrate the structures and implement request workflows | `src/FurnitureManager.cpp` |
| Member 2 | Stack | `include/Stack.h` |
| Member 3 | Queue, Linear Search, Insertion Sort | `include/Queue.h` |
| Member 4 | Linked List | `include/LinkedList.h` |
| Member 5 | Binary Search Tree | `include/BST.h` |

`include/FurnitureRequest.h`, `include/FurnitureManager.h`, and `src/main.cpp` are shared project files. Do not change their declarations/menu without agreement with the leader.

## Important rules

- Implement the assigned class and all its methods in the one assigned file only.
- Do not create a second `.cpp` file for your data structure.
- Do not use STL containers to replace Stack, Queue, Linked List, or BST.
- `LinkedList` owns the request records. `BST` stores pointers to those records and must not delete the records.
- `Queue` stores request IDs only.
- Keep the public method signatures unchanged. If a signature genuinely must change, discuss it with the leader first.
- Do not edit another member's assigned file.

## Build (after all assigned methods are implemented)

Open a terminal in this folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -I include src/main.cpp src/FurnitureManager.cpp -o FurnitureManager
```

Run on Windows PowerShell:

```powershell
.\FurnitureManager.exe
```

The starter project is intentionally not linkable until the team implements the declared methods.

## Project folders

- `include/`: shared data model, interfaces, and the four member implementation files.
- `src/`: leader integration and provided menu.
- `docs/`: interface and workflow rules.
