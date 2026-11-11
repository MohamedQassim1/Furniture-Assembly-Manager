# Test Plan

<<<<<<< HEAD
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
=======
Record the actual result and pass/fail status when implementation is ready. These cases are intended for module testing first, then full-system testing.

| ID | Area | Test | Expected result |
|---|---|---|---|
| T01 | Linked List | Insert first request | One record; size is 1. |
| T02 | Linked List | Insert duplicate ID | Rejected; existing record unchanged. |
| T03 | Linked List | Search existing and missing IDs | Correct pointer / `nullptr`. |
| T04 | Linked List | Remove head, middle, tail and only node | Correct links and count; no memory leak. |
| T05 | Linked List | Count each status | Correct counts, including zero. |
| T06 | BST | Insert IDs in random order | All unique IDs searchable. |
| T07 | BST | Insert duplicate ID or null pointer | Rejected. |
| T08 | BST | Remove leaf, one-child and two-child nodes | Remaining tree searches correctly. |
| T09 | BST | Inorder traversal | IDs appear in ascending order. |
| T10 | Queue | Enqueue and dequeue | FIFO order is preserved. |
| T11 | Queue | Dequeue/front on empty queue | Return false; no crash. |
| T12 | Queue | Fill, overflow, wrap-around, refill | Full/empty state and order remain correct. |
| T13 | Stack | Push, peek and pop | LIFO order is preserved. |
| T14 | Stack | Pop/peek on empty stack | Return false; no crash. |
| T15 | Algorithms | Linear Search first, last, missing ID | Correct pointer / `nullptr`. |
| T16 | Algorithms | Insertion Sort unsorted quantities | Ascending order. |
| T17 | Algorithms | Sort empty, one item and equal quantities | No crash; valid order. |
| T18 | Manager | Add several requests | Unique IDs; records indexed and queued. |
| T19 | Manager | Schedule next request | First valid pending request becomes InProgress. |
| T20 | Manager | Cancel queued request, then schedule | Cancelled ID is skipped. |
| T21 | Manager | Complete a Pending request directly | Rejected with clear message. |
| T22 | Manager | Update then Undo | Previous editable values are restored. |
| T23 | Manager | Delete a request and search it | Removed from list and BST; search fails. |
| T24 | Manager | Display sorted requests | Sorted display does not change Linked List order. |
| T25 | Menu | Enter letters where a number is expected | Input handled safely; menu recovers. |
| T26 | Menu | Enter invalid menu option | Clear error; program continues. |

## Test record template

For each test, record: date, tester, test ID, actual result, Pass/Fail, and notes.
>>>>>>> origin/main
