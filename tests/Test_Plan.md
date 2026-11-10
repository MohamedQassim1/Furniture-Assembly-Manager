# Furniture Assembly Request Manager — Test Plan

Run these tests after the corresponding data structures and manager operations have been implemented. Record the actual result and Pass/Fail during execution.

| ID | Feature | Test input / action | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| T01 | Add request | Add a request with valid customer, phone, furniture type, positive quantity and address | Request is stored with a unique ID and Pending status | To be tested | Not run |
| T02 | Input validation | Enter a non-numeric menu choice | Error message appears; program continues | To be tested | Not run |
| T03 | Input validation | Enter zero or negative quantity | Input is rejected and requested again | To be tested | Not run |
| T04 | Search | Search for an existing request ID | Correct request is returned/displayed | To be tested | Not run |
| T05 | Search | Search for an ID that does not exist | Clear not-found message; no data changes | To be tested | Not run |
| T06 | Update | Update details of an existing request | Details change; request ID and workflow status remain unchanged | To be tested | Not run |
| T07 | Delete | Delete an existing request | Request is removed from the main record store and its BST index | To be tested | Not run |
| T08 | Delete | Delete a non-existing ID | Clear failure message; structures remain consistent | To be tested | Not run |
| T09 | Queue / FIFO | Add multiple pending requests and schedule repeatedly | Requests are selected in the same order they entered the queue | To be tested | Not run |
| T10 | Queue empty state | Schedule when no pending requests exist | Clear message; no crash or invalid access | To be tested | Not run |
| T11 | Workflow | Schedule a Pending request | Its status becomes InProgress | To be tested | Not run |
| T12 | Workflow | Complete an InProgress request | Its status becomes Completed | To be tested | Not run |
| T13 | Workflow | Cancel an eligible request | Its status becomes Cancelled and cannot continue through normal workflow | To be tested | Not run |
| T14 | Undo / Stack | Update a request, then undo | Previous supported details are restored | To be tested | Not run |
| T15 | Undo empty state | Undo when no supported update exists | Clear message; no crash | To be tested | Not run |
| T16 | Linked List | Display all requests and check size/empty state | All stored records appear; count is correct | To be tested | Not run |
| T17 | BST | Search and traverse the index | Search finds matching IDs; traversal visits indexed requests in the documented order | To be tested | Not run |
| T18 | Statistics | Display counts by request status | Counts match the records currently stored | To be tested | Not run |
| T19 | Sorting | Display requests sorted by quantity | Quantities are in ascending order; original stored order is unchanged | To be tested | Not run |
| T20 | Consistency | Delete/cancel a request that still has an ID in the pending queue, then schedule | Stale queue entry is safely skipped; no invalid pointer or incorrect scheduling | To be tested | Not run |
| T21 | Menu | Enter an unsupported menu number | Invalid-choice message appears; menu is shown again | To be tested | Not run |
| T22 | Exit | Select 0 | Program exits normally | To be tested | Not run |

## Test completion record
- Tester:
- Date:
- Compiler and version:
- Build result:
- Tests passed:
- Tests failed:
- Defects found and fixes:
