# Furniture Assembly Request Manager

**Course:** CS212 – Data Structures (C++)  
**Project type:** Team practical project

## Project overview

A menu-driven C++ application for managing furniture assembly requests, from registration and scheduling to completion or cancellation. The project demonstrates four manually implemented data structures and their integration in one application.

## Data structures

| Structure | Role in the application |
|---|---|
| Linked List | Owns and stores the full request records. |
| Binary Search Tree (BST) | Indexes request records by their unique request ID. |
| Queue | Keeps request IDs waiting for scheduling, using FIFO order. |
| Stack | Keeps before/after snapshots for supported Undo operations. |

The Linked List is the only owner of `FurnitureRequest` records. The BST stores non-owning pointers to those records, while the Queue stores IDs only. This ownership rule is important when deleting a request.

## Request workflow

- New requests start as `Pending`.
- Scheduling the next valid queued request changes it to `InProgress`.
- An in-progress request can be marked `Completed`.
- A pending or in-progress request can be `Cancelled`.
- Cancelled requests are not scheduled again. Stale IDs left in the Queue are skipped by the manager.

## Algorithms

- BST search by request ID: average `O(log n)`, worst `O(n)`.
- Linear Search by request ID: `O(n)`.
- Insertion Sort by quantity: best `O(n)`, average/worst `O(n^2)`.

Sorting is performed on a temporary array of pointers, so displaying sorted results does not reorder the Linked List.

## Project layout

```text
include/   Header files and shared interfaces
src/       C++ implementations and main.cpp
tests/     Test cases or test source files
docs/      Architecture, interface contract and test plan
screenshots/ Evidence for the final report
```

## Build

The project uses CMake and a C++17 compiler. Once all implementation files have been completed, build from the project root:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the build output directory. The exact executable path depends on the operating system and generator.

> **Development note:** The headers and project setup describe the agreed interfaces. The `.cpp` files are implemented by the assigned team members. The project is not expected to link successfully until those implementations are added.

## Team workflow

1. Work only on the feature branch assigned to you.
2. Do not change shared headers or another member's files without discussing it with the team leader.
3. Compile and test your own implementation before pushing.
4. Push your branch and open a Pull Request into `main`.
5. The team leader reviews and merges the Pull Request after checking integration.

## Current status

Preparation stage: shared interfaces and architecture are being finalized. Implementation and testing status should be updated as the team progresses.
