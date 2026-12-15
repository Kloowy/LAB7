#include "ball.h"
#include "bricks.h"
#include "config.h"
#include "game.h"
#include "levels.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static bool nearf(float a, float b) {
    return fabsf(a - b) < 0.05f;
}

static void test_bricks_dynamic_memory_and_bounds(void) {
    BrickGrid *grid = bricks_create(2);
    assert(grid != NULL);
    assert(grid->count == 0);
    assert(grid->capacity == 2);
    assert(grid->active == 0);

    // Adding more bricks than initial capacity triggers safe realloc growth
    for (int i = 0; i < 6; i++) {
        Brick b = {
            .pos = {40.0f + i * 74.0f, 100.0f},
            .width = BRICK_WIDTH,
            .height = BRICK_HEIGHT,
            .hp = 1,
            .max_hp = 1,
            .has_powerup = false
        };
        assert(bricks_add(grid, b));
    }

    assert(grid->count == 6);
    assert(grid->capacity >= 6);
    assert(grid->active == 6);

    // Out-of-bounds and NULL safety checks
    assert(bricks_damage(grid, 6) == 0);
    assert(bricks_damage(grid, 999) == 0);
    assert(bricks_damage(NULL, 0) == 0);
    bricks_destroy(NULL);

    bricks_destroy(grid);
}

static void test_durability_scoring_and_powerup(void) {
    BrickGrid *grid = bricks_create(2);
    assert(grid != NULL);

    Brick normal = {
        .pos = {100.0f, 120.0f},
        .width = BRICK_WIDTH,
        .height = BRICK_HEIGHT,
        .hp = 1,
        .max_hp = 1,
        .has_powerup = false
    };
    Brick strong_pu = {
        .pos = {250.0f, 120.0f},
        .width = BRICK_WIDTH,
        .height = BRICK_HEIGHT,
        .hp = 2,
        .max_hp = 2,
        .has_powerup = true
    };
    assert(bricks_add(grid, normal));
    assert(bricks_add(grid, strong_pu));
    assert(grid->active == 2);

    // Hit normal brick from below -> destroyed in 1 hit, awards SCORE_NORMAL_BRICK
    Ball ball = {
        .pos = {134.0f, 120.0f + BRICK_HEIGHT + 5.0f},
        .vel = {100.0f, -350.0f},
        .radius = 8.0f,
        .speed = 365.0f,
        .attached = false
    };
    BrickHitResult r1 = bricks_resolve_ball_collision(grid, &ball);
    assert(r1.hit);
    assert(r1.destroyed);
    assert(r1.points == SCORE_NORMAL_BRICK);
    assert(!r1.spawn_powerup);
    assert(grid->items[0].hp == 0);
    assert(grid->active == 1);

    // Hit 2-hit power-up brick once -> survives with 1 HP, NO score, NO power-up yet
    ball.pos = (Vec2){284.0f, 120.0f + BRICK_HEIGHT + 5.0f};
    ball.vel = (Vec2){0.0f, -350.0f};
    BrickHitResult r2 = bricks_resolve_ball_collision(grid, &ball);
    assert(r2.hit);
    assert(!r2.destroyed);
    assert(r2.points == 0);
    assert(!r2.spawn_powerup);
    assert(grid->items[1].hp == 1);
    assert(grid->active == 1);

    // Hit 2-hit power-up brick a second time -> destroyed, awards SCORE_STRONG_BRICK + spawns power-up
    ball.pos = (Vec2){284.0f, 120.0f + BRICK_HEIGHT + 5.0f};
    ball.vel = (Vec2){0.0f, -350.0f};
    BrickHitResult r3 = bricks_resolve_ball_collision(grid, &ball);
    assert(r3.hit);
    assert(r3.destroyed);
    assert(r3.points == SCORE_STRONG_BRICK);
    assert(r3.spawn_powerup);
    assert(nearf(r3.powerup_origin.x, 250.0f + BRICK_WIDTH * 0.5f));
    assert(nearf(r3.powerup_origin.y, 120.0f + BRICK_HEIGHT * 0.5f));
    assert(grid->items[1].hp == 0);
    assert(grid->active == 0);
    assert(level_is_cleared(grid));

    bricks_destroy(grid);
}

static void test_collision_all_four_faces_and_attached(void) {
    BrickGrid *grid = bricks_create(1);
    assert(grid != NULL);
    Brick b = {
        .pos = {200.0f, 200.0f},
        .width = 68.0f,
        .height = 24.0f,
        .hp = 2,
        .max_hp = 2,
        .has_powerup = false
    };
    assert(bricks_add(grid, b));

    // Attached ball must never collide with bricks
    Ball attached_ball = {
        .pos = {234.0f, 212.0f},
        .vel = {0.0f, -300.0f},
        .radius = 8.0f,
        .speed = 300.0f,
        .attached = true
    };
    BrickHitResult r_att = bricks_resolve_ball_collision(grid, &attached_ball);
    assert(!r_att.hit);
    assert(grid->items[0].hp == 2);

    // 1) Top face hit
    grid->items[0].hp = 2;
    Ball top_ball = {{234.0f, 195.0f}, {120.0f, 320.0f}, 8.0f, 340.0f, false};
    BrickHitResult r_top = bricks_resolve_ball_collision(grid, &top_ball);
    assert(r_top.hit);
    assert(top_ball.vel.y < 0.0f);
    assert(top_ball.vel.x > 0.0f);
    assert(top_ball.pos.y <= 200.0f - 8.0f);

    // 2) Bottom face hit
    grid->items[0].hp = 2;
    Ball bot_ball = {{234.0f, 229.0f}, {-120.0f, -320.0f}, 8.0f, 340.0f, false};
    BrickHitResult r_bot = bricks_resolve_ball_collision(grid, &bot_ball);
    assert(r_bot.hit);
    assert(bot_ball.vel.y > 0.0f);
    assert(bot_ball.vel.x < 0.0f);
    assert(bot_ball.pos.y >= 224.0f + 8.0f);

    // 3) Left face hit
    grid->items[0].hp = 2;
    Ball left_ball = {{195.0f, 212.0f}, {320.0f, -90.0f}, 8.0f, 332.0f, false};
    BrickHitResult r_left = bricks_resolve_ball_collision(grid, &left_ball);
    assert(r_left.hit);
    assert(left_ball.vel.x < 0.0f);
    assert(left_ball.vel.y < 0.0f);
    assert(left_ball.pos.x <= 200.0f - 8.0f);

    // 4) Right face hit
    grid->items[0].hp = 2;
    Ball right_ball = {{273.0f, 212.0f}, {-320.0f, 90.0f}, 8.0f, 332.0f, false};
    BrickHitResult r_right = bricks_resolve_ball_collision(grid, &right_ball);
    assert(r_right.hit);
    assert(right_ball.vel.x > 0.0f);
    assert(right_ball.vel.y > 0.0f);
    assert(right_ball.pos.x >= 268.0f + 8.0f);

    bricks_destroy(grid);
}

static void test_max_speed_deep_penetration_and_no_repeated_damage(void) {
    BrickGrid *grid = bricks_create(1);
    assert(grid != NULL);
    Brick strong = {
        .pos = {200.0f, 150.0f},
        .width = BRICK_WIDTH,
        .height = BRICK_HEIGHT,
        .hp = 2,
        .max_hp = 2,
        .has_powerup = false
    };
    assert(bricks_add(grid, strong));

    // Simulate a very fast ball (650 px/s, dt = MAX_DT) penetrating deeply from above
    // so its center lands in the lower half of the brick.
    Ball ball = {
        .pos = {234.0f, 166.0f},
        .vel = {60.0f, 650.0f},
        .radius = 8.0f,
        .speed = 653.0f,
        .attached = false
    };

    BrickHitResult hit = bricks_resolve_ball_collision(grid, &ball);
    assert(hit.hit);
    assert(!hit.destroyed);
    assert(grid->items[0].hp == 1);
    // Must push back out the TOP face (entry face), NOT tunnel out the bottom!
    assert(ball.vel.y < 0.0f);
    assert(ball.pos.y <= 150.0f - ball.radius);

    // Advance several frames: sustained overlap must NEVER happen
    for (int step = 0; step < 5; step++) {
        ball.pos.x += ball.vel.x * (1.0f / 60.0f);
        ball.pos.y += ball.vel.y * (1.0f / 60.0f);
        BrickHitResult follow = bricks_resolve_ball_collision(grid, &ball);
        assert(!follow.hit);
        assert(grid->items[0].hp == 1);
    }

    bricks_destroy(grid);
}

static void test_adjacent_brick_seam_at_max_speed(void) {
    BrickGrid *grid = bricks_create(2);
    assert(grid != NULL);

    Brick left = {
        .pos = {100.0f, 120.0f},
        .width = BRICK_WIDTH,
        .height = BRICK_HEIGHT,
        .hp = 2,
        .max_hp = 2,
        .has_powerup = false
    };
    Brick right = {
        .pos = {100.0f + BRICK_WIDTH + BRICK_GAP_X, 120.0f},
        .width = BRICK_WIDTH,
        .height = BRICK_HEIGHT,
        .hp = 2,
        .max_hp = 2,
        .has_powerup = false
    };
    assert(bricks_add(grid, left));
    assert(bricks_add(grid, right));

    // Strike right on the boundary/seam between left and right bricks moving up-right at max speed
    float seam_x = 100.0f + BRICK_WIDTH + BRICK_GAP_X * 0.5f;
    Ball ball = {
        .pos = {seam_x + 1.0f, 120.0f + BRICK_HEIGHT + 4.0f},
        .vel = {220.0f, -600.0f},
        .radius = 8.0f,
        .speed = 640.0f,
        .attached = false
    };

    BrickHitResult hit = bricks_resolve_ball_collision(grid, &ball);
    assert(hit.hit);
    // Velocity must bounce cleanly downward without false side-flip or double-flip
    assert(ball.vel.y > 0.0f);
    assert(ball.vel.x > 0.0f);
    assert(ball.pos.y >= 120.0f + BRICK_HEIGHT + ball.radius);

    // Exactly ONE brick lost 1 HP (4 -> 3)
    int total_hp = grid->items[0].hp + grid->items[1].hp;
    assert(total_hp == 3);

    // Subsequent frame must not cause a second hit
    ball.pos.x += ball.vel.x * (1.0f / 60.0f);
    ball.pos.y += ball.vel.y * (1.0f / 60.0f);
    BrickHitResult next = bricks_resolve_ball_collision(grid, &ball);
    assert(!next.hit);

    bricks_destroy(grid);
}

static void test_three_levels_and_progression(void) {
    assert(!level_is_valid(-1));
    assert(!level_is_valid(TOTAL_LEVELS));
    assert(level_create(-1) == NULL);
    assert(level_create(TOTAL_LEVELS) == NULL);

    size_t counts[TOTAL_LEVELS] = {0};

    for (int lvl = 0; lvl < TOTAL_LEVELS; lvl++) {
        assert(level_is_valid(lvl));
        BrickGrid *grid = level_create(lvl);
        assert(grid != NULL);
        assert(grid->count > 0);
        assert(grid->capacity == grid->count);
        assert(grid->active == grid->count);
        assert(!level_is_cleared(grid));

        size_t normal_cnt = 0;
        size_t strong_cnt = 0;
        size_t powerup_cnt = 0;

        for (size_t i = 0; i < grid->count; i++) {
            const Brick *b = &grid->items[i];
            assert(b->pos.x >= 0.0f);
            assert(b->pos.x + b->width <= SCREEN_WIDTH);
            assert(b->pos.y >= PLAY_TOP);
            assert(b->pos.y + b->height < SCREEN_HEIGHT);
            assert(b->hp == b->max_hp);
            if (b->max_hp == 1) normal_cnt++;
            if (b->max_hp == 2) strong_cnt++;
            if (b->has_powerup) powerup_cnt++;
        }

        assert(normal_cnt > 0);
        assert(strong_cnt > 0);
        assert(powerup_cnt > 0);

        counts[lvl] = grid->count;
        bricks_destroy(grid);
    }

    // All three levels have distinct brick counts (distinct heap sizes)
    assert(counts[0] != counts[1]);
    assert(counts[1] != counts[2]);
    assert(counts[0] != counts[2]);

    // Test progression 0 -> 1 -> 2 -> WIN
    int current_level = 0;
    BrickGrid *grid = level_create(0);
    assert(grid != NULL);
    assert(grid->count == counts[0]);

    assert(level_advance(&current_level, &grid) == LEVEL_ADVANCE_NEXT);
    assert(current_level == 1);
    assert(grid != NULL && grid->count == counts[1]);

    assert(level_advance(&current_level, &grid) == LEVEL_ADVANCE_NEXT);
    assert(current_level == 2);
    assert(grid != NULL && grid->count == counts[2]);

    assert(level_advance(&current_level, &grid) == LEVEL_ADVANCE_WIN);
    assert(current_level == TOTAL_LEVELS - 1);

    bricks_destroy(grid);
}

static void test_game_integration_and_reload_stress(void) {
    GameState *game = game_create();
    assert(game != NULL);
    assert(game->paddle != NULL);
    assert(game->ball != NULL);
    assert(game->bricks != NULL);
    assert(game->powerup != NULL);
    assert(game->current_level == 0);
    assert(game->bricks->active == game->bricks->count);

    game_reset(game);
    assert(game->screen == STATE_PLAYING);

    // Use the real heap-allocated game->ball to strike the designated power-up brick in level 0
    size_t pu_idx = 0;
    bool found_pu = false;
    for (size_t i = 0; i < game->bricks->count; i++) {
        if (game->bricks->items[i].has_powerup) {
            pu_idx = i;
            found_pu = true;
            break;
        }
    }
    assert(found_pu);

    const float dt = 1.0f / 60.0f;
    Brick *pu_brick = &game->bricks->items[pu_idx];
    game->ball->attached = false;
    game->ball->vel = (Vec2){0.0f, -380.0f};
    game->ball->pos = (Vec2){
        pu_brick->pos.x + pu_brick->width * 0.5f,
        pu_brick->pos.y + pu_brick->height + game->ball->radius + 2.0f
    };
    game_update(game, dt);

    assert(game->score == SCORE_NORMAL_BRICK);
    assert(game->powerup->active);
    assert(game->ball->vel.y > 0.0f);

    // Verify losing a life keeps remaining bricks intact and re-attaches ball
    size_t bricks_before_life_loss = game->bricks->active;
    int lives_before = game->lives;
    game->ball->pos = (Vec2){SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT + game->ball->radius + 5.0f};
    game->ball->vel = (Vec2){0.0f, 380.0f};
    game_update(game, dt);
    assert(game->lives == lives_before - 1);
    assert(game->ball->attached);
    assert(game->bricks->active == bricks_before_life_loss);

    // Clear all bricks in level 0, 1, 2 -> verify automatic progression and STATE_WIN
    for (int expected_level = 0; expected_level < TOTAL_LEVELS; expected_level++) {
        assert(game->current_level == expected_level);
        for (size_t i = 0; i < game->bricks->count; i++) {
            while (game->bricks->items[i].hp > 0) {
                bricks_damage(game->bricks, i);
            }
        }
        assert(level_is_cleared(game->bricks));
        game_update(game, dt);
        if (expected_level < TOTAL_LEVELS - 1) {
            assert(game->ball->attached);
        }
    }

    assert(game->screen == STATE_WIN);
    assert(game->current_level == TOTAL_LEVELS - 1);

    // Stress test repeated level reloads and game resets (memory leak & stability check)
    for (int iter = 0; iter < 100; iter++) {
        assert(level_load(&game->bricks, iter % TOTAL_LEVELS));
        assert(game->bricks != NULL);
        assert(game->bricks->active == game->bricks->count);
        game_reset(game);
        assert(game->current_level == 0);
        assert(game->bricks != NULL);
        assert(game->ball->attached);
    }

    game_destroy(game);
}

static void test_high_speed_bounce_simulation(void) {
    // NULL guard on bricks_draw is safe even without an active raylib window
    bricks_draw(NULL);

    BrickGrid *grid = level_create(2);
    assert(grid != NULL);
    for (size_t i = 0; i < grid->count; i++) {
        if (grid->items[i].max_hp == 2) {
            bricks_damage(grid, i); // now hp == 1 (damaged 2-hit)
            break;
        }
    }

    // Run a 600-frame high-speed ball simulation bouncing inside the play area against level 2
    Ball ball = {
        .pos = {400.0f, 320.0f},
        .vel = {390.0f, -520.0f}, // ~650 px/s speed
        .radius = 8.0f,
        .speed = 650.0f,
        .attached = false
    };

    const float dt = 1.0f / 60.0f;
    size_t total_hits = 0;
    for (int frame = 0; frame < 600 && !level_is_cleared(grid); frame++) {
        ball.pos.x += ball.vel.x * dt;
        ball.pos.y += ball.vel.y * dt;

        // Simple wall bounces so the ball stays in the arena
        if (ball.pos.x - ball.radius < 0.0f) {
            ball.pos.x = ball.radius;
            ball.vel.x = fabsf(ball.vel.x);
        } else if (ball.pos.x + ball.radius > SCREEN_WIDTH) {
            ball.pos.x = SCREEN_WIDTH - ball.radius;
            ball.vel.x = -fabsf(ball.vel.x);
        }
        if (ball.pos.y - ball.radius < PLAY_TOP) {
            ball.pos.y = PLAY_TOP + ball.radius;
            ball.vel.y = fabsf(ball.vel.y);
        } else if (ball.pos.y + ball.radius > SCREEN_HEIGHT) {
            ball.pos.y = SCREEN_HEIGHT - ball.radius;
            ball.vel.y = -fabsf(ball.vel.y);
        }

        BrickHitResult hit = bricks_resolve_ball_collision(grid, &ball);
        if (hit.hit) {
            total_hits++;
            // Verify speed magnitude is preserved (no NaN, no stuck zero velocity)
            float speed = sqrtf(ball.vel.x * ball.vel.x + ball.vel.y * ball.vel.y);
            assert(fabsf(speed - 650.0f) < 1.0f);
        }
    }

    assert(total_hits > 0);
    bricks_destroy(grid);
}

int main(void) {
    test_bricks_dynamic_memory_and_bounds();
    test_durability_scoring_and_powerup();
    test_collision_all_four_faces_and_attached();
    test_max_speed_deep_penetration_and_no_repeated_damage();
    test_adjacent_brick_seam_at_max_speed();
    test_three_levels_and_progression();
    test_game_integration_and_reload_stress();
    test_high_speed_bounce_simulation();
    printf("All S2 tests passed!\n");
    return 0;
}
