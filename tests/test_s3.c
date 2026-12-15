#include "config.h"
#include "game.h"
#include "powerup.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static bool nearf(float a, float b) {
    return fabsf(a - b) < 0.01f;
}

static void test_powerup_wall_catch_and_expiry(void) {
    PowerUp *pu = powerup_create();
    assert(pu != NULL);

    // Платформа прижата вплотную к правой стене
    Paddle paddle = {
        .pos = {SCREEN_WIDTH - 100.0f, 540.0f},
        .width = 100.0f,
        .base_width = 100.0f,
        .height = 16.0f,
        .speed = 400.0f
    };

    powerup_spawn(pu, (Vec2){SCREEN_WIDTH - 20.0f, 535.0f});
    assert(pu->active);
    assert(pu->pos.x + pu->width <= SCREEN_WIDTH);

    // Один шаг -> пикап касается платформы у правой стены
    powerup_update(pu, &paddle, 0.05f);
    assert(!pu->active);
    assert(pu->effect_on);
    assert(nearf(paddle.width, 100.0f * PADDLE_WIDEN_FACTOR));
    assert(paddle.pos.x >= 0.0f);
    assert(paddle.pos.x + paddle.width <= SCREEN_WIDTH);

    // Ждем окончания таймера -> ширина должна вернуться к base_width
    powerup_update(pu, &paddle, POWERUP_DURATION + 0.1f);
    assert(!pu->effect_on);
    assert(nearf(pu->timer, 0.0f));
    assert(nearf(paddle.width, paddle.base_width));

    // Ловим снова и проверяем сброс (restart) во время активного эффекта
    powerup_spawn(pu, (Vec2){paddle.pos.x + 20.0f, 535.0f});
    powerup_update(pu, &paddle, 0.05f);
    assert(pu->effect_on);

    powerup_reset(pu, &paddle);
    assert(!pu->active);
    assert(!pu->effect_on);
    assert(nearf(pu->timer, 0.0f));
    assert(nearf(paddle.width, paddle.base_width));

    powerup_destroy(pu);
}

static void test_pause_freezes_powerup_and_restart(void) {
    GameState *game = game_create();
    assert(game != NULL);
    assert(game->screen == STATE_START);
    assert(game->lives == STARTING_LIVES);

    game_reset(game);
    assert(game->screen == STATE_PLAYING);

    powerup_spawn(game->powerup, (Vec2){400.0f, 100.0f});
    float y_before = game->powerup->pos.y;

    // На паузе game_update не должен двигать пикап
    game->screen = STATE_PAUSED;
    game_update(game, 0.5f);
    assert(nearf(game->powerup->pos.y, y_before));

    // В игре пикап падает
    game->screen = STATE_PLAYING;
    game_update(game, 0.5f);
    assert(game->powerup->pos.y > y_before);

    // Рестарт сбрасывает очки, жизни, уровень и пикап
    game->score = 500;
    game->lives = 1;
    game->current_level = 2;
    game_reset(game);
    assert(game->score == 0);
    assert(game->lives == STARTING_LIVES);
    assert(game->current_level == 0);
    assert(!game->powerup->active);

    game_destroy(game);
}

int main(void) {
    test_powerup_wall_catch_and_expiry();
    test_pause_freezes_powerup_and_restart();
    printf("All S3 tests passed!\n");
    return 0;
}
