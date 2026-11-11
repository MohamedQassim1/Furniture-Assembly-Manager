# Team Tasks – One File Per Member

## Member 1 – Leader Member / System Manager
File: `src/FurnitureManager.cpp`

Implement the methods declared in `include/FurnitureManager.h`. Integrate all four structures, generate unique IDs, validate business rules, keep the Linked List and BST synchronized, handle stale queue IDs safely, and implement the menu-facing operations. Do not implement another member's data structure.

## Member 2 – Stack
File: `include/Stack.h`

Implement constructor/destructor, `push`, `pop`, `peek`, `isEmpty`, `size`, and `display`. Use a linked stack of `UndoAction` objects.

## Member 3 – Queue and Algorithms
File: `include/Queue.h`

Implement Queue constructor/destructor, `enqueue`, `dequeue`, `front`, `isEmpty`, `isFull`, `size`, and `display`. Also implement `Algorithms::linearSearch` and `Algorithms::insertionSortByQuantity` in this same file. Queue stores IDs, not full records.

## Member 4 – Linked List
File: `include/LinkedList.h`

Implement constructor/destructor, `insert`, `remove`, `search`, `update`, `display`, `size`, `isEmpty`, `countByStatus`, and `copyToArray`. The list owns the records.

## Member 5 – Binary Search Tree
File: `include/BST.h`

Implement constructor/destructor, insertion, search, removal (leaf / one child / two children), traversals, `findMin`, `findMax`, and `isEmpty`. The tree indexes pointers owned by Linked List; do not delete the pointed-to records.

## Shared files

`FurnitureRequest.h`, `FurnitureManager.h`, and `src/main.cpp` are shared. Do not change them casually. Discuss any required interface change with the leader before editing.
