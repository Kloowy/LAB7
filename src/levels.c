#include "levels.h"
#include "bricks.h"
#include "config.h"
#include <stddef.h>

// Legend for level layout maps:
//   '.' = empty cell
//   '1' = normal brick (1 HP)
//   '2' = strong brick (2 HP)
//   'P' = normal brick (1 HP) holding the paddle-widening power-up
//   'Q' = strong brick (2 HP) holding the paddle-widening power-up
typedef struct {
    const char *rows[LEVEL_ROWS];
} LevelLayout;

static const LevelLayout LEVEL_LAYOUTS[TOTAL_LEVELS] = {
    // Level 1: Classic Wall (36 bricks: 28 normal, 8 two-hit, 1 power-up)
    {
        .rows = {
            ".22222222.",
            "1111111111",
            "1111111111",
            ".111P1111.",
            "..........",
            ".........."
        }
    },
    // Level 2: Pyramid Fortress (34 bricks: 22 normal, 12 two-hit, 1 power-up)
    {
        .rows = {
            "....22....",
            "...2112...",
            "..212212..",
            ".211P1112.",
            "2111111112",
            "..11..11.."
        }
    },
    // Level 3: Twin Pillars Citadel (44 bricks: 23 normal, 21 two-hit, 2 power-ups)
    {
        .rows = {
            "222.22.222",
            "212.Q2.212",
            "2111111112",
            ".212..212.",
            "11.1P11.11",
            "..21..12.."
        }
    }
};

static bool parse_brick_cell(char symbol, int *out_hp, bool *out_powerup) {
    switch (symbol) {
        case '1':
            *out_hp = 1;
            *out_powerup = false;
            return true;
        case '2':
            *out_hp = 2;
            *out_powerup = false;
            return true;
        case 'P':
            *out_hp = 1;
            *out_powerup = true;
            return true;
        case 'Q':
            *out_hp = 2;
            *out_powerup = true;
            return true;
        default:
            return false;
    }
}

static size_t count_layout_bricks(const LevelLayout *layout) {
    size_t count = 0;
    int hp = 0;
    bool has_powerup = false;

    for (int row = 0; row < LEVEL_ROWS; row++) {
        for (int col = 0; col < LEVEL_COLS; col++) {
            char cell = layout->rows[row][col];
            if (cell == '\0') {
                break;
            }
            if (parse_brick_cell(cell, &hp, &has_powerup)) {
                count++;
            }
        }
    }

    return count;
}

bool level_is_valid(int level_index) {
    return level_index >= 0 && level_index < TOTAL_LEVELS;
}

bool level_is_cleared(const BrickGrid *grid) {
    return grid != NULL && grid->active == 0;
}

BrickGrid *level_create(int level_index) {
    if (!level_is_valid(level_index)) {
        return NULL;
    }

    const LevelLayout *layout = &LEVEL_LAYOUTS[level_index];
    size_t brick_count = count_layout_bricks(layout);

    BrickGrid *grid = bricks_create(brick_count);
    if (!grid) {
        return NULL;
    }

    for (int row = 0; row < LEVEL_ROWS; row++) {
        for (int col = 0; col < LEVEL_COLS; col++) {
            char cell = layout->rows[row][col];
            if (cell == '\0') {
                break;
            }

            int hp = 0;
            bool has_powerup = false;
            if (!parse_brick_cell(cell, &hp, &has_powerup)) {
                continue;
            }

            Brick brick = {
                .pos = {
                    BRICK_OFFSET_X + (float)col * (BRICK_WIDTH + BRICK_GAP_X),
                    BRICK_OFFSET_Y + (float)row * (BRICK_HEIGHT + BRICK_GAP_Y)
                },
                .width = BRICK_WIDTH,
                .height = BRICK_HEIGHT,
                .hp = hp,
                .max_hp = hp,
                .has_powerup = has_powerup
            };

            if (!bricks_add(grid, brick)) {
                bricks_destroy(grid);
                return NULL;
            }
        }
    }

    return grid;
}

bool level_load(BrickGrid **grid_slot, int level_index) {
    if (!grid_slot || !level_is_valid(level_index)) {
        return false;
    }

    BrickGrid *next = level_create(level_index);
    if (!next) {
        return false;
    }

    bricks_destroy(*grid_slot);
    *grid_slot = next;
    return true;
}

LevelAdvanceStatus level_advance(int *current_level, BrickGrid **grid_slot) {
    if (!current_level || !grid_slot) {
        return LEVEL_ADVANCE_ERROR;
    }

    int next_level = *current_level + 1;
    if (next_level >= TOTAL_LEVELS) {
        *current_level = TOTAL_LEVELS - 1;
        return LEVEL_ADVANCE_WIN;
    }

    if (!level_load(grid_slot, next_level)) {
        return LEVEL_ADVANCE_ERROR;
    }

    *current_level = next_level;
    return LEVEL_ADVANCE_NEXT;
}
