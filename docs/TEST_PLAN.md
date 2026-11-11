# Test Plan

Complete this table after the team implements the methods. Record actual results; do not mark tests passed before running them.

| ID | Test | Expected result | Actual result |
|---|---|---|---|
| T01 | Insert one request into Linked List | Request stored; size increases | Not run |
| T02 | Search existing and missing IDs | Correct pointer / not found | Not run |
| T03 | Remove head, middle, and tail list nodes | Correct links and size | Not run |
| T04 | Stack push, peek, pop, empty pop | LIFO behavior; empty pop handled | Not run |
| T05 | Queue enqueue/dequeue | FIFO behavior | Not run |
| T06 | Enqueue into full queue / dequeue empty queue | Operation rejected safely | Not run |
| T07 | BST insert and search | Correct ID lookup | Not run |
| T08 | BST remove leaf, one-child, two-child nodes | Remaining searches/traversal correct | Not run |
| T09 | Add request through manager | Unique ID; record indexed and queued | Not run |
| T10 | Schedule multiple requests | Valid Pending requests enter InProgress in FIFO order | Not run |
| T11 | Cancel/delete a queued request, then schedule | Stale queue ID safely skipped | Not run |
| T12 | Update then Undo | Previous supported values restored | Not run |
| T13 | Linear Search | Finds matching ID or returns null | Not run |
| T14 | Insertion Sort by quantity | Temporary results sorted ascending; stored list unchanged | Not run |
| T15 | Complete a non-InProgress request | Rejected with clear message | Not run |
