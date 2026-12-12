#include "game.h"
#include "config.h"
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

    // TODO [S1]: вернуть мяч на платформу (attached = true), кирпичи НЕ трогать
}

// Общая логика перехода на следующий уровень / победы
static void game_advance_level(GameState *game) {
    game->current_level++;
    if (game->current_level >= TOTAL_LEVELS) {
        game->current_level = TOTAL_LEVELS - 1;
        game->screen = STATE_WIN;
        return;
    }

    powerup_reset(game->powerup, game->paddle);
    // TODO [S2]: освободить старую сетку кирпичей и загрузить game->current_level
    // TODO [S1]: вернуть мяч на платформу
}

GameState *game_create(void) {
    GameState *game = calloc(1, sizeof(GameState));
    if (!game) return NULL;

    game->powerup = powerup_create();
    if (!game->powerup) {
        free(game);
        return NULL;
    }

    // TODO [S1]: game->paddle = paddle_create(); game->ball = ball_create();
    // TODO [S2]: game->bricks = ... (загрузить уровень 0)
    // Не забудь проверить на NULL и вызвать game_destroy(game) при ошибке.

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
    // TODO [S1]: paddle_destroy(game->paddle); ball_destroy(game->ball);
    // TODO [S2]: bricks_destroy(game->bricks);
    free(game);
}

void game_reset(GameState *game) {
    if (!game) return;

    game->score = 0;
    game->lives = STARTING_LIVES;
    game->current_level = 0;
    game->screen = STATE_PLAYING;

    powerup_reset(game->powerup, game->paddle);
    // TODO [S1]: сбросить позицию платформы и прилепить мяч к платформе
    // TODO [S2]: пересоздать кирпичи для уровня 0 (free + malloc)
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

            // TODO [S1]: запуск мяча по SPACE, чтение влево/вправо для платформы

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
                    game->current_level = lvl;
                    powerup_reset(game->powerup, game->paddle);
                    // TODO [S2]: загрузить кирпичи уровня lvl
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

    // TODO [S1]: paddle_update(game->paddle, dt);
    // TODO [S1]: ball_update(game->ball, game->paddle, dt);
    // TODO [S2]: проверка столкновений мяча с кирпичами:
    //            - очки начислять ТОЛЬКО когда brick->hp стал 0
    //            - если у сломанного кирпича has_powerup == true -> powerup_spawn(game->powerup, ...)

    powerup_update(game->powerup, game->paddle, dt);

    // TODO [S1]: если мяч упал ниже SCREEN_HEIGHT -> game_lose_life(game);
    // TODO [S2]: если game->bricks && game->bricks->active == 0 -> game_advance_level(game);
}

void game_draw(const GameState *game) {
    if (!game) return;

    if (game->screen != STATE_START) {
        // TODO [S2]: bricks_draw(game->bricks);
        // TODO [S1]: paddle_draw(game->paddle); ball_draw(game->ball);
        powerup_draw(game->powerup);
    }

    ui_draw(game);
}
