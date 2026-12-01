#pragma once
#include "Models.h"

// Role 4: Sort a display copy of requests by estimatedMinutes, then ID.
// Do not reorder the waiting Queue or change request statuses.
void insertionSortRequests(Request* items, int count);
