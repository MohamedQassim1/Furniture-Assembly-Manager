# Shared Interface Contract

Do not change public method signatures or shared model fields without team-leader approval.

| File | Owner | Contract / important rule |
|---|---|---|
| `include/FurnitureRequest.h` | Shared | Request record and status enum; ID is manager-assigned. |
| `include/Stack.h` | Member 1 | Manual linked Stack; stores before/after snapshots; no `std::stack`. |
| `include/Queue.h` | Member 2 | Manual circular-array FIFO Queue; stores IDs only; no `std::queue`. |
| `include/LinkedList.h` | Member 3 | Owns request records; `search` returns a non-owning pointer. |
| `include/BST.h` | Member 4 | Indexes by requestId; owns BST nodes only, never request records. Implement min/max. |
| `include/Algorithms.h` | Member 2 | Linear Search and Insertion Sort; do not use STL algorithms as replacements. |
| `include/FurnitureManager.h` | Shared | Public operations used by main; manager coordinates structures. |
| `src/FurnitureManager.cpp` | Member 5 | Business rules and cross-structure consistency. |
| `src/main.cpp` | Member 5 | Input, menu, output; do not duplicate data-structure logic. |

## Required helper behavior

### LinkedList
- `insert`: reject duplicate request IDs.
- `remove`: unlink and delete the owned node.
- `search`: return matching record pointer or `nullptr`.
- `update`: update details while preserving request ID and status.
- `countByStatus`: count records matching a status.
- `copyToArray`: copy pointers to existing records, up to capacity; do not allocate/delete records.

### BST
- Reject null pointers and duplicate IDs.
- `remove` deletes the BST node only, never the FurnitureRequest.
- Implement inorder, preorder, postorder, `findMin`, and `findMax`.

### Queue
- Circular array; maintain `frontIndex`, `rearIndex`, and `count`.
- `enqueue` returns false when full. `dequeue` and `front` return false when empty.
- Manager checks each dequeued ID still exists and is Pending.

### Stack
- Linked nodes, no STL stack.
- `pop` and `peek` return false when empty.
- Destructor frees every node.

### Algorithms
- Linear Search by requestId: O(n).
- Stable Insertion Sort by quantity: best O(n), average/worst O(n^2).
- Sort only a temporary array of pointers, never the stored list.

## Integration / memory rules

- The LinkedList owns records; the BST only references them.
- When deleting a request, remove its BST node before deleting its LinkedList node.
- Queue may contain stale IDs after delete/cancel; Manager must skip invalid/non-Pending IDs.
- Request IDs are immutable after assignment.
- Undo scope in the current design is the last supported update only.
