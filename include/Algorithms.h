#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "FurnitureRequest.h"

// Separate algorithms used by the manager for searching and sorting.
class Algorithms {
public:
    // Returns a pointer to the matching request, or nullptr if it is not found.
    static FurnitureRequest* linearSearch(
        FurnitureRequest** requests,
        int size,
        int requestId
    );

    // Sorts the pointer array in ascending order by quantity.
    // The original LinkedList order is not changed.
    static void insertionSortByQuantity(
        FurnitureRequest** requests,
        int size
    );
};

#endif // ALGORITHMS_H
