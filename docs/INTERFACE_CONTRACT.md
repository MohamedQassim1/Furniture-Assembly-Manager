# Shared Interface Contract

This document describes how team members' modules are expected to work together. Do not change a public function signature without agreement from the team leader and the affected module owner.

| File / class | Agreed responsibility | Important rules |
|---|---|---|
| `FurnitureRequest.h` | Shared request model and status values | `requestId` is unique; manager assigns it. |
| `LinkedList.h` | Main record storage | Owns records; `search` returns a non-owning pointer. |
| `BST.h` | ID index | Owns tree nodes only; never deletes request records. |
| `Queue.h` | FIFO scheduling | Stores request IDs only. |
| `Stack.h` | Undo history | Stores before/after copies for supported updates. |
| `Algorithms.h` | Required separate algorithms | Linear Search and Insertion Sort operate on an array of request pointers. |
| `FurnitureManager.h` | System coordination | The only layer that should update multiple structures for one business operation. |

## Function expectations

### LinkedList
- `insert`: adds a copy of a request; rejects a duplicate ID.
- `remove`: removes by ID and frees its own node.
- `search`: returns a pointer to the stored record or `nullptr`.
- `update`: updates the matching record while preserving the record's identity and status unless explicitly agreed otherwise.
- `countByStatus`: counts records in the requested state.
- `copyToArray`: copies at most `capacity` record pointers and returns the number copied. A null array or non-positive capacity should safely return zero.

### BST
- `insert`: rejects null and duplicate IDs.
- `search`: returns the indexed record pointer or `nullptr`.
- `remove`: removes only the tree node; it must not delete the record.
- Traversals display records in the requested order.

### Queue
- Implement as a circular array, not `std::queue`.
- `dequeue` and `front` return `false` when empty and must not read invalid memory.
- Queue stores IDs; it does not decide whether a request is still eligible for scheduling. The manager checks the Linked List and status.

### Stack
- Implement manually using linked nodes, not `std::stack`.
- `pop` and `peek` return `false` when empty.
- `pop` copies the action to the output parameter and releases the removed stack node.

### Algorithms
- Linear Search returns `nullptr` for invalid input or when no ID matches.
- Insertion Sort sorts ascending by `quantity`; equal quantities may retain their relative order.
- Neither algorithm allocates nor deletes the request records.

## Important pointer rule

A pointer returned by `LinkedList::search` or `BST::search` must not be used after its request is deleted. The manager must remove the BST entry before deleting the Linked List record.
