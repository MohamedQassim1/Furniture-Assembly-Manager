# Furniture Assembly Request Manager

CS212 - Data Structures | Project 145 | Team 145 | Practical Section 7240 | C++17 | Final version

A console application for registering furniture assembly requests, tracking their required components, processing waiting requests in arrival order, and inspecting recent completions. All records are kept in memory during a single run.

## Requirements

- A C++17-compatible compiler (GCC, Clang, or Microsoft Visual C++).
- A terminal; no database, external library, or internet connection is required to run.
- Python 3 is optional, only for reproducing the automated tests.

## Build and run

Download or clone the repository and open the project root in a terminal:

```sh
git clone https://github.com/MohamedQassim1/Furniture-Assembly-Manager.git
cd Furniture-Assembly-Manager
```

Windows PowerShell (MinGW/GCC):

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o "$env:TEMP\Furniture.exe"
& "$env:TEMP\Furniture.exe"
```

Linux/macOS (GCC or compatible `g++`):

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o Furniture
./Furniture
```

Visual Studio Developer Command Prompt (MSVC):

```bat
cl /std:c++17 /EHsc /W4 main.cpp /Fe:Furniture.exe
Furniture.exe
```

Only `main.cpp` needs to be compiled; the implementations are in the included headers. Run the compiler from the root directory. Use option `0` to exit. The GCC commands were tested; the MSVC command is an alternative that should be checked on the demonstration laptop.

## Source files

| File | Purpose |
|---|---|
| `main.cpp` | Console menu, strict integer input, dispatch and results |
| `Models.h` | Request and component records, status, validation and printing |
| `AssemblySystem.h` | Rules and coordination between structures |
| `BST.h` | Request records indexed by unique ID |
| `Queue.h` | Waiting request IDs, first-in first-out |
| `Stack.h` | Completion history IDs, last-in first-out |
| `LinkedList.h` | Component records, keyed by request ID and component ID |
| `Sorting.h` | Manual insertion sort by estimated minutes, then ID |

## Implementation notes

- Linked structures use private `unlink` helpers for safe removal and cleanup.
- `BST::insertNode` uses `Node*&` recursion (O(h) call stack); `printTree` serves both traversals.
- `prepareRequest`, `validName`, and `printCount` reduce repeated validation and output.
- Related menu options share input and select their action with a condition.

## Menu

| Option | Action |
|---:|---|
| 1 | Add request |
| 2 | Update pending request |
| 3 | Search request by ID |
| 4 | Cancel pending request |
| 5 | Delete completed/cancelled request |
| 6 | Show all requests (inorder) |
| 7 | Show BST preorder |
| 8 | Add component |
| 9 | Update component |
| 10 | Remove component |
| 11 | Search component |
| 12 | Show components of request |
| 13 | Show waiting queue (FIFO) |
| 14 | View next request |
| 15 | Complete next ready request |
| 16 | Show completion history (LIFO) |
| 17 | View latest completion |
| 18 | Remove latest history entry |
| 19 | Show requests sorted by time, then ID |
| 20 | Show counts |
| 0 | Exit |

## Try a workflow

1. Add request 102 (Desk, 50 minutes), then 101 (Chair, 30 minutes).
2. Add components for request 102: Legs 4/4, Screws 8/6 (required/available); add Seat 1/1 for 101.
3. Choose 15. Request 102 cannot be completed because it is short of screws. The ready request 101 is not allowed to jump ahead.
4. Update Screws to 8/8 using option 9. Choose 15 twice. The completion order is 102 then 101; history shows 101 then 102.
5. Use options 6, 13, 16 and 20 to inspect the synchronized state. Option 19 shows a sorted copy and does not change FIFO order.

Cancellation removes a pending ID from the queue. Deletion is allowed only after cancellation or completion and removes linked components and any history entry. Removing a history entry alone does not undo completion.

## Validation and limitations

- Positive request and component IDs; unique request IDs and unique `(requestId, componentId)` pairs.
- Names are trimmed and must contain 1–100 bytes; estimated minutes must be 1–1440.
- Required quantity is 1–10000; available quantity is 0–10000.
- Requests need at least one component and sufficient quantities to complete. Only pending requests can be edited or have their components changed.
- Data is not saved between runs. Stock quantities are recorded per request, not shared or consumed from a global inventory. FIFO can block behind a shortage. The BST is not self-balancing; insertion sort is intended for small collections.

## Tests and evidence

`Report/Report.pdf` contains the project documentation; `Screenshots/` contains terminal evidence; `Tests/` contains the test table, full inputs, outputs and reproducible test script. Source commit: `c64c9c752101b905811683c971c763610b1c6a62`. The final-version source has 737 physical lines (49 fewer than the previous release). GCC and Clang strict C++17 builds passed, as did all 113 response checks, direct module assertions and ASan/UBSan. All captured outputs match the previous version. The revised Windows build must still be checked on the demonstration laptop. These tests are not exhaustive guarantees.

To reproduce on Linux after compiling:

```sh
python3 Tests/run_tests.py "$(pwd)/Furniture" all /tmp/furniture-retest
```

Windows PowerShell after compiling:

```powershell
python Tests/run_tests.py "$env:TEMP\Furniture.exe" all "$env:TEMP\furniture-retest"
```


## Fresh release verification - 7 December 2026

The unchanged 737-line C++ source was freshly tested: GCC and Clang strict C++17 builds, 113/113 console checks, ASan/UBSan with leak detection, direct module assertions and the separately compiled all-in-one study copy passed. All 18 generated input/output/CSV/JSON files exactly match the previous verified results. The nine Screenshots files are fresh Linux terminal captures; the approved report's embedded figures remain historical valid captures. The approved report and test-case PDF are synchronized with the Drive versions for source commit c64c9c7.

`Tests/run_tests.py` prints the dynamically calculated SHA-256 of the adjacent eight source files (sorted filename + NUL + binary SHA-256 digest for each file) and the executable SHA-256 separately. The adjacent-source fingerprint is `5e767336608598884d6c4b765771da903f4b6f4fb75b0d30bdeffa8d5ed24ce6`; the earlier `63e5b1467c00526b19425658679959cdadc10ddf090279a35a437fcd18979345` is the verified SHA-256 under the earlier algorithm (sorted filename + NUL + raw bytes + NUL). Neither is a Git commit. The runner does not itself prove that the executable was built from those files; compile the source directly before running tests.

This GitHub repository is the canonical submission package. Each member submits their own TXT on eLearning. Confirm the latest eLearning deadline, official roster and discussion schedule, and run the project on the demonstration laptop.

## Team and acknowledgement

The team roster, assigned responsibilities and verified contributions belong in the project report. AI assistance was used in code review, implementation support, testing and document preparation; team members must review the final material and acknowledge assistance according to university policy.
