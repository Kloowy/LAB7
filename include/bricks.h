#ifndef BRICKS_H
#define BRICKS_H

#include "types.h"

typedef struct {
    bool hit;            // true if the ball hit an active brick
    bool destroyed;      // true only when brick hp reached 0
    int points;          // points awarded (0 if brick survived the hit)
    bool spawn_powerup;  // true if a destroyed brick releases a power-up
    Vec2 powerup_origin; // center of the destroyed power-up brick
} BrickHitResult;

// Allocate a BrickGrid on the heap with the requested initial capacity.
BrickGrid *bricks_create(size_t capacity);

// Free the brick array and the BrickGrid struct itself (safe on NULL).
void bricks_destroy(BrickGrid *grid);

// Append a brick to the grid, growing capacity with realloc if needed.
bool bricks_add(BrickGrid *grid, Brick brick);

// Reduce durability of brick at `index` by 1.
// Returns awarded points if destroyed, or 0 if still intact / invalid.
int bricks_damage(BrickGrid *grid, size_t index);

// Detect and resolve ball-brick collision (at most one brick per step),
// push the ball out of overlap, bounce the proper velocity component,
// and apply durability damage once per contact.
BrickHitResult bricks_resolve_ball_collision(BrickGrid *grid, Ball *ball);

// Draw all active bricks with distinct visuals for normal, intact 2-hit,
// damaged 2-hit (cracked), and power-up-bearing bricks.
void bricks_draw(const BrickGrid *grid);

#endif // BRICKS_H
