#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "FurnitureRequest.h"

class Algorithms {
public:
    static FurnitureRequest* linearSearch(
        FurnitureRequest** requests,
        int size,
        int requestId
    );

    static void insertionSortByQuantity(
        FurnitureRequest** requests,
        int size
    );
};

#endif