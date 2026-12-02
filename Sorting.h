#pragma once
#include "Models.h"

// Time, then ID
inline void insertionSortRequests(Request* items, int count) {
    if (!items || count <= 1) return;
    for (int i = 1; i < count; ++i) {
        Request key = items[i];
        int j = i - 1;
        while (j >= 0 &&
               (items[j].estimatedMinutes > key.estimatedMinutes ||
               (items[j].estimatedMinutes == key.estimatedMinutes &&
                items[j].id > key.id))) {
            items[j + 1] = items[j];
            --j;
        }
        items[j + 1] = key;
    }
}
