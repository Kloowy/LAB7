#include "bricks.h"
#include "config.h"
#include <float.h>
#include <math.h>
#include <raylib.h>
#include <stdlib.h>

#define COLLISION_EPSILON 0.05f

static float clampf(float value, float min_val, float max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

// Compute squared distance from circle center to the closest point on a brick.
static float ball_brick_dist_sq(const Ball *ball, const Brick *brick, float *out_dx, float *out_dy) {
    float closest_x = clampf(ball->pos.x, brick->pos.x, brick->pos.x + brick->width);
    float closest_y = clampf(ball->pos.y, brick->pos.y, brick->pos.y + brick->height);
    float dx = ball->pos.x - closest_x;
    float dy = ball->pos.y - closest_y;

    if (out_dx) *out_dx = dx;
    if (out_dy) *out_dy = dy;
    return dx * dx + dy * dy;
}

// Resolve overlap and bounce velocity for a single colliding brick.
static void resolve_single_brick_bounce(Ball *ball, const Brick *brick) {
    float bx = brick->pos.x;
    float by = brick->pos.y;
    float bw = brick->width;
    float bh = brick->height;
    float r = ball->radius;

    float dx = 0.0f;
    float dy = 0.0f;
    ball_brick_dist_sq(ball, brick, &dx, &dy);

    bool bounce_x = false;
    int normal_sign = 0; // -1 for left/top face, +1 for right/bottom face

    bool x_outside = fabsf(dx) > 1e-5f;
    bool y_outside = fabsf(dy) > 1e-5f;

    if (!x_outside && y_outside) {
        // Ball center is within the brick's X span -> flat top or bottom hit
        bounce_x = false;
        normal_sign = (dy < 0.0f) ? -1 : 1;
    } else if (x_outside && !y_outside) {
        // Ball center is within the brick's Y span -> flat left or right hit
        bounce_x = true;
        normal_sign = (dx < 0.0f) ? -1 : 1;
    } else if (x_outside && y_outside) {
        // Corner hit: prefer the face the ball is actually moving into.
        // This prevents false side-bounces on seams between adjacent bricks.
        int nx = (dx < 0.0f) ? -1 : 1;
        int ny = (dy < 0.0f) ? -1 : 1;
        bool into_x = (ball->vel.x * (float)nx) < 0.0f;
        bool into_y = (ball->vel.y * (float)ny) < 0.0f;

        if (into_x && !into_y) {
            bounce_x = true;
            normal_sign = nx;
        } else if (!into_x && into_y) {
            bounce_x = false;
            normal_sign = ny;
        } else if (fabsf(dx) > fabsf(dy)) {
            bounce_x = true;
            normal_sign = nx;
        } else {
            bounce_x = false;
            normal_sign = ny;
        }
    } else {
        // Ball center penetrated inside the brick (possible at maximum speed).
        // Use backtrack entry time (penetration / |vel|) to find the true entry face.
        float pen_left   = (ball->pos.x + r) - bx;
        float pen_right  = (bx + bw) - (ball->pos.x - r);
        float pen_top    = (ball->pos.y + r) - by;
        float pen_bottom = (by + bh) - (ball->pos.y - r);

        float t_x = FLT_MAX;
        float t_y = FLT_MAX;
        int nx = (pen_left < pen_right) ? -1 : 1;
        int ny = (pen_top < pen_bottom) ? -1 : 1;

        if (fabsf(ball->vel.x) > 1e-5f) {
            if (ball->vel.x > 0.0f) {
                nx = -1;
                t_x = pen_left / ball->vel.x;
            } else {
                nx = 1;
                t_x = pen_right / (-ball->vel.x);
            }
        }
        if (fabsf(ball->vel.y) > 1e-5f) {
            if (ball->vel.y > 0.0f) {
                ny = -1;
                t_y = pen_top / ball->vel.y;
            } else {
                ny = 1;
                t_y = pen_bottom / (-ball->vel.y);
            }
        }

        if (t_x < FLT_MAX || t_y < FLT_MAX) {
            if (t_x < t_y) {
                bounce_x = true;
                normal_sign = nx;
            } else {
                bounce_x = false;
                normal_sign = ny;
            }
        } else {
            // Fallback if velocity is zero: push out along minimum overlap axis
            float min_x = (pen_left < pen_right) ? pen_left : pen_right;
            float min_y = (pen_top < pen_bottom) ? pen_top : pen_bottom;
            if (min_x < min_y) {
                bounce_x = true;
                normal_sign = nx;
            } else {
                bounce_x = false;
                normal_sign = ny;
            }
        }
    }

    // Separate ball completely outside the brick and enforce outgoing velocity
    // so sustained overlap cannot trigger repeated damage on subsequent frames.
    if (bounce_x) {
        if (normal_sign < 0) {
            ball->pos.x = bx - r - COLLISION_EPSILON;
            ball->vel.x = -fabsf(ball->vel.x);
        } else {
            ball->pos.x = bx + bw + r + COLLISION_EPSILON;
            ball->vel.x = fabsf(ball->vel.x);
        }
    } else {
        if (normal_sign < 0) {
            ball->pos.y = by - r - COLLISION_EPSILON;
            ball->vel.y = -fabsf(ball->vel.y);
        } else {
            ball->pos.y = by + bh + r + COLLISION_EPSILON;
            ball->vel.y = fabsf(ball->vel.y);
        }
    }
}

BrickGrid *bricks_create(size_t capacity) {
    BrickGrid *grid = calloc(1, sizeof(BrickGrid));
    if (!grid) {
        return NULL;
    }

    if (capacity > 0) {
        grid->items = calloc(capacity, sizeof(Brick));
        if (!grid->items) {
            free(grid);
            return NULL;
        }
        grid->capacity = capacity;
    }

    return grid;
}

void bricks_destroy(BrickGrid *grid) {
    if (!grid) {
        return;
    }

    free(grid->items);
    grid->items = NULL;
    grid->count = 0;
    grid->capacity = 0;
    grid->active = 0;
    free(grid);
}

bool bricks_add(BrickGrid *grid, Brick brick) {
    if (!grid) {
        return false;
    }

    if (grid->count >= grid->capacity) {
        size_t new_capacity = (grid->capacity == 0) ? 16 : grid->capacity * 2;
        Brick *resized = realloc(grid->items, new_capacity * sizeof(Brick));
        if (!resized) {
            return false;
        }
        grid->items = resized;
        grid->capacity = new_capacity;
    }

    grid->items[grid->count] = brick;
    grid->count++;
    if (brick.hp > 0) {
        grid->active++;
    }
    return true;
}

int bricks_damage(BrickGrid *grid, size_t index) {
    if (!grid || !grid->items || index >= grid->count) {
        return 0;
    }

    Brick *brick = &grid->items[index];
    if (brick->hp <= 0) {
        return 0;
    }

    brick->hp--;
    if (brick->hp > 0) {
        // Two-hit brick survived first hit: no points until destroyed
        return 0;
    }

    if (grid->active > 0) {
        grid->active--;
    }

    return (brick->max_hp >= 2) ? SCORE_STRONG_BRICK : SCORE_NORMAL_BRICK;
}

BrickHitResult bricks_resolve_ball_collision(BrickGrid *grid, Ball *ball) {
    BrickHitResult result = {0};

    if (!grid || !grid->items || !ball || ball->attached || ball->radius <= 0.0f) {
        return result;
    }

    bool found = false;
    size_t best_index = 0;
    float best_dist_sq = FLT_MAX;
    float best_center_dist_sq = FLT_MAX;
    float r_sq = ball->radius * ball->radius;

    // Pick the single deepest-overlapping active brick to avoid double-flipping
    // velocity when hitting the boundary between two adjacent bricks.
    for (size_t i = 0; i < grid->count; i++) {
        const Brick *b = &grid->items[i];
        if (b->hp <= 0) {
            continue;
        }

        float dist_sq = ball_brick_dist_sq(ball, b, NULL, NULL);
        if (dist_sq < r_sq) {
            float center_dx = ball->pos.x - (b->pos.x + b->width * 0.5f);
            float center_dy = ball->pos.y - (b->pos.y + b->height * 0.5f);
            float center_dist_sq = center_dx * center_dx + center_dy * center_dy;

            if (!found ||
                dist_sq < best_dist_sq - 1e-4f ||
                (fabsf(dist_sq - best_dist_sq) <= 1e-4f && center_dist_sq < best_center_dist_sq)) {
                found = true;
                best_index = i;
                best_dist_sq = dist_sq;
                best_center_dist_sq = center_dist_sq;
            }
        }
    }

    if (!found) {
        return result;
    }

    Brick *hit_brick = &grid->items[best_index];
    resolve_single_brick_bounce(ball, hit_brick);

    result.hit = true;
    int points = bricks_damage(grid, best_index);
    if (points > 0) {
        result.destroyed = true;
        result.points = points;
        if (hit_brick->has_powerup) {
            result.spawn_powerup = true;
            result.powerup_origin = (Vec2){
                hit_brick->pos.x + hit_brick->width * 0.5f,
                hit_brick->pos.y + hit_brick->height * 0.5f
            };
            hit_brick->has_powerup = false;
        }
    }

    return result;
}

static void draw_cracks(const Brick *brick) {
    int x = (int)brick->pos.x;
    int y = (int)brick->pos.y;
    int w = (int)brick->width;
    int h = (int)brick->height;
    Color crack_color = (Color){60, 28, 12, 255};

    // Visible jagged crack lines so a damaged 2-hit brick is unmistakable
    DrawLine(x + w / 4, y + 2, x + w / 2 - 4, y + h / 2, crack_color);
    DrawLine(x + w / 2 - 4, y + h / 2, x + w / 2 + 5, y + h / 2 - 2, crack_color);
    DrawLine(x + w / 2 + 5, y + h / 2 - 2, x + (3 * w) / 4, y + h - 2, crack_color);
    DrawLine(x + w / 2 - 4, y + h / 2, x + w / 3, y + h - 3, crack_color);
}

void bricks_draw(const BrickGrid *grid) {
    if (!grid || !grid->items) {
        return;
    }

    for (size_t i = 0; i < grid->count; i++) {
        const Brick *b = &grid->items[i];
        if (b->hp <= 0) {
            continue;
        }

        Rectangle rect = {b->pos.x, b->pos.y, b->width, b->height};
        Color fill;
        Color border;
        Color highlight;

        if (b->max_hp >= 2 && b->hp == 2) {
            // Intact 2-hit armored brick (strong red-crimson with metallic rim)
            fill = (Color){210, 62, 58, 255};
            border = (Color){245, 220, 210, 255};
            highlight = (Color){245, 120, 110, 255};
        } else if (b->max_hp >= 2 && b->hp == 1) {
            // Damaged 2-hit brick (amber/orange with visible cracks)
            fill = (Color){225, 148, 56, 255};
            border = (Color){125, 65, 20, 255};
            highlight = (Color){250, 195, 120, 255};
        } else {
            // Normal 1-hit brick (bright sky blue)
            fill = (Color){64, 168, 232, 255};
            border = (Color){24, 78, 122, 255};
            highlight = (Color){130, 210, 255, 255};
        }

        DrawRectangleRec(rect, fill);
        DrawRectangle((int)b->pos.x + 2, (int)b->pos.y + 2, (int)b->width - 4, 4, highlight);

        if (b->max_hp >= 2 && b->hp == 2) {
            // Extra inner armor frame for intact 2-hit bricks
            Rectangle inner = {b->pos.x + 4.0f, b->pos.y + 4.0f, b->width - 8.0f, b->height - 8.0f};
            DrawRectangleLinesEx(rect, 2.0f, border);
            DrawRectangleLinesEx(inner, 1.0f, (Color){145, 32, 30, 255});
        } else {
            DrawRectangleLinesEx(rect, 1.5f, border);
        }

        if (b->max_hp >= 2 && b->hp == 1) {
            draw_cracks(b);
        }

        if (b->has_powerup) {
            // Subtle gold frame and center badge indicating a designated power-up brick
            DrawRectangleLinesEx(rect, 2.0f, GOLD);
            int cx = (int)(b->pos.x + b->width * 0.5f);
            int cy = (int)(b->pos.y + b->height * 0.5f);
            DrawRectangle(cx - 5, cy - 1, 10, 3, GOLD);
            DrawRectangle(cx - 1, cy - 5, 3, 11, GOLD);
        }
    }
}
