#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "FurnitureRequest.h"

// MEMBER 2: Implement the required standalone algorithms in this file.
class Algorithms {
public:
    // Linear Search by requestId. Return nullptr if invalid/not found. O(n).
    static FurnitureRequest* linearSearch(
        FurnitureRequest** requests, int size, int requestId) {
        // TODO: Implement Linear Search.
        (void)requests;
        (void)size;
        (void)requestId;
        return nullptr;
    }

    // Stable Insertion Sort by ascending quantity; sort pointer array only.
    // Best O(n), average/worst O(n^2).
    static void insertionSortByQuantity(FurnitureRequest** requests, int size) {
        // TODO: Implement Insertion Sort; do not reorder LinkedList records.
        (void)requests;
        (void)size;
    }
};

#endif // ALGORITHMS_H
