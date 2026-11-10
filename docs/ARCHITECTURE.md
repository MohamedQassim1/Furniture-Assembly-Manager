# Architecture and Design Decisions

## 1. Main components

`FurnitureManager` is the coordinator. It validates operations and keeps the Linked List, BST, Queue and Stack consistent. The menu in `main.cpp` should call the manager instead of manipulating structures directly.

## 2. Data ownership

- `LinkedList` owns each `FurnitureRequest` record.
- `BST` owns only its tree nodes. Its `FurnitureRequest*` values are non-owning pointers into the Linked List. Destroying the BST must not delete request records.
- `Queue` stores integer request IDs, not pointers.
- `Stack` owns its own nodes and stores copies of before/after request values.

When a request is deleted, the manager must remove its ID from the BST before removing the record from the Linked List. This prevents a dangling pointer in the index.

## 3. Queue behaviour

The Queue is FIFO and stores IDs of requests that were pending when enqueued. A request can later be cancelled or deleted while its ID remains in the Queue. When scheduling, the manager repeatedly dequeues IDs until it finds a record that still exists and is still `Pending`, or until the Queue is empty. This avoids needing an arbitrary removal operation in the Queue.

## 4. Request lifecycle

- Add: manager assigns a unique ID and sets status to `Pending`; insert into Linked List and BST, then enqueue the ID.
- Schedule: dequeue the next valid pending ID and change its status to `InProgress`.
- Complete: only an `InProgress` request can become `Completed`.
- Cancel: a `Pending` or `InProgress` request can become `Cancelled`. Completed and cancelled requests are terminal.
- Delete: remove from BST first, then Linked List.

If insertion into one structure fails, the manager must roll back any earlier successful insertion so that the structures do not disagree.

## 5. Update and Undo scope

For the first integrated version, Undo supports update operations only. An update stores a `before` and `after` snapshot in the Stack. Undo restores the previous editable customer/furniture details. It must not change the request ID or silently move the request to another workflow status. Add, delete, schedule, complete and cancel are not undoable in this version.

## 6. Sorting and searching

The manager obtains pointers from the Linked List into a temporary array, then calls `Algorithms::insertionSortByQuantity`. The list itself remains unchanged. `Algorithms::linearSearch` demonstrates a separate linear search; the BST is the primary ID index.

## 7. Input validation

The menu layer should reject non-numeric menu input, invalid IDs, empty customer names, empty phone numbers, non-positive quantities, and invalid menu choices. Failed operations should print a clear message and return to the menu without crashing.
