#ifndef LEVELS_H
#define LEVELS_H

#include "types.h"

typedef enum {
    LEVEL_ADVANCE_NEXT = 0, // Successfully loaded the next level
    LEVEL_ADVANCE_WIN,      // Final level cleared -> player wins
    LEVEL_ADVANCE_ERROR     // Invalid arguments or allocation failure
} LevelAdvanceStatus;

// Returns true if level_index is within [0, TOTAL_LEVELS - 1].
bool level_is_valid(int level_index);

// Returns true when the grid exists and no active bricks remain.
bool level_is_cleared(const BrickGrid *grid);

// Allocate and populate a heap-allocated BrickGrid sized for level_index.
BrickGrid *level_create(int level_index);

// Replace *grid_slot with a freshly allocated grid for level_index,
// freeing the previous grid safely without leaking memory.
bool level_load(BrickGrid **grid_slot, int level_index);

// Advance progression to the next level, or signal victory after the last level.
LevelAdvanceStatus level_advance(int *current_level, BrickGrid **grid_slot);

#endif // LEVELS_H
