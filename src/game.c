#include "game.h"
#include "ball.h"
#include "bricks.h"
#include "config.h"
#include "levels.h"
#include "paddle.h"
#include "powerup.h"
#include "ui.h"
#include <raylib.h>
#include <stdlib.h>

// Общая логика потери жизни (используется и в обычной игре, и в test_mode)
static void game_lose_life(GameState *game) {
    game->lives--;
    if (game->lives <= 0) {
        game->lives = 0;
        game->screen = STATE_GAME_OVER;
        return;
    }

    ball_reset(game->ball, game->paddle);
}

// Общая логика перехода на следующий уровень / победы
static void game_advance_level(GameState *game) {
    LevelAdvanceStatus status = level_advance(&game->current_level, &game->bricks);
    if (status == LEVEL_ADVANCE_WIN) {
        game->screen = STATE_WIN;
        return;
    }
    if (status != LEVEL_ADVANCE_NEXT) {
        return;
    }

    powerup_reset(game->powerup, game->paddle);
    ball_reset(game->ball, game->paddle);
}

GameState *game_create(void) {
    GameState *game = calloc(1, sizeof(GameState));
    if (!game) return NULL;

    game->powerup = powerup_create();
    game->paddle = paddle_create();
    game->ball = ball_create();
    game->bricks = level_create(0);
    if (!game->powerup || !game->paddle || !game->ball || !game->bricks) {
        game_destroy(game);
        return NULL;
    }

    ball_reset(game->ball, game->paddle);

    game->screen = STATE_START;
    game->lives = STARTING_LIVES;
    game->score = 0;
    game->current_level = 0;
    game->test_mode = false;
    return game;
}

void game_destroy(GameState *game) {
    if (!game) return;

    powerup_destroy(game->powerup);
    game->powerup = NULL;
    paddle_destroy(game->paddle);
    game->paddle = NULL;
    ball_destroy(game->ball);
    game->ball = NULL;
    bricks_destroy(game->bricks);
    game->bricks = NULL;
    free(game);
}

void game_reset(GameState *game) {
    if (!game) return;

    game->score = 0;
    game->lives = STARTING_LIVES;
    game->current_level = 0;
    game->screen = STATE_PLAYING;

    powerup_reset(game->powerup, game->paddle);
    paddle_reset(game->paddle);
    ball_reset(game->ball, game->paddle);
    level_load(&game->bricks, 0);
}

void game_handle_input(GameState *game) {
    if (!game) return;

    // Тестовый режим для защиты включается/выключается в любой момент на T
    if (IsKeyPressed(KEY_T)) {
        game->test_mode = !game->test_mode;
    }

    switch (game->screen) {
        case STATE_START:
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                game_reset(game);
            }
            break;

        case STATE_PLAYING:
            if (IsKeyPressed(KEY_P)) {
                game->screen = STATE_PAUSED;
                break;
            }
            if (IsKeyPressed(KEY_R)) {
                game_reset(game);
                break;
            }

            if (game->ball && game->ball->attached && IsKeyPressed(KEY_SPACE)) {
                ball_launch(game->ball);
            }

            // Горячие клавиши тест-мода (вызывают ту же игровую логику)
            if (game->test_mode) {
                if (IsKeyPressed(KEY_U)) {
                    powerup_spawn(game->powerup, (Vec2){SCREEN_WIDTH * 0.5f, PLAY_TOP + 40.0f});
                }
                if (IsKeyPressed(KEY_L)) {
                    game_lose_life(game);
                }
                if (IsKeyPressed(KEY_K)) {
                    game_advance_level(game);
                }
                if (IsKeyPressed(KEY_B)) {
                    game->score += SCORE_NORMAL_BRICK;
                }
                if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_THREE)) {
                    int lvl = IsKeyPressed(KEY_ONE) ? 0 : (IsKeyPressed(KEY_TWO) ? 1 : 2);
                    if (level_load(&game->bricks, lvl)) {
                        game->current_level = lvl;
                        powerup_reset(game->powerup, game->paddle);
                        ball_reset(game->ball, game->paddle);
                    }
                }
            }
            break;

        case STATE_PAUSED:
            if (IsKeyPressed(KEY_P)) {
                game->screen = STATE_PLAYING;
            } else if (IsKeyPressed(KEY_R)) {
                game_reset(game);
            }
            break;

        case STATE_GAME_OVER:
        case STATE_WIN:
            if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER)) {
                game_reset(game);
            }
            break;
    }
}

void game_update(GameState *game, float dt) {
    // На паузе, старте и финальных экранах симуляция полностью стоит
    if (!game || game->screen != STATE_PLAYING) return;

    paddle_update(game->paddle, dt);
    bool lost_ball = ball_update(game->ball, game->paddle, dt);

    if (!lost_ball) {
        BrickHitResult hit = bricks_resolve_ball_collision(game->bricks, game->ball);
        if (hit.destroyed) {
            game->score += hit.points;
            if (hit.spawn_powerup) {
                powerup_spawn(game->powerup, hit.powerup_origin);
            }
        }
    }

    powerup_update(game->powerup, game->paddle, dt);

    if (lost_ball) {
        game_lose_life(game);
        return;
    }

    if (level_is_cleared(game->bricks)) {
        game_advance_level(game);
    }
}

void game_draw(const GameState *game) {
    if (!game) return;

    if (game->screen != STATE_START) {
        bricks_draw(game->bricks);
        paddle_draw(game->paddle);
        ball_draw(game->ball);
        powerup_draw(game->powerup);
    }

    ui_draw(game);
}
