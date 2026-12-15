#include "paddle.h"
#include "config.h"
#include <raylib.h>
#include <stdlib.h>

Paddle *paddle_create(void) {
    Paddle *paddle = calloc(1, sizeof(Paddle));
    if (paddle == NULL) {
        return NULL;
    }
    paddle_reset(paddle);
    return paddle;
}

void paddle_destroy(Paddle *paddle) {
    free(paddle);
}

void paddle_reset(Paddle *paddle) {
    if (!paddle) return;

    paddle->speed = PADDLE_SPEED;
    paddle->width = PADDLE_WIDTH;
    paddle->height = PADDLE_HEIGHT;
    paddle->base_width = PADDLE_WIDTH;
    paddle->pos.x = (SCREEN_WIDTH - paddle->width) / 2.0f;
    paddle->pos.y = PADDLE_Y;
}

void paddle_update(Paddle *paddle, float dt) {
    if (!paddle) return;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        paddle->pos.x -= paddle->speed * dt;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        paddle->pos.x += paddle->speed * dt;
    }
    if (paddle->pos.x < 0.0f) {
        paddle->pos.x = 0.0f;
    }
    if (paddle->pos.x + paddle->width > SCREEN_WIDTH) {
        paddle->pos.x = SCREEN_WIDTH - paddle->width;
    }
}

void paddle_draw(const Paddle *paddle) {
    if (!paddle) return;

    Rectangle rect = {paddle->pos.x, paddle->pos.y, paddle->width, paddle->height};
    DrawRectangleRec(rect, WHITE);
}
