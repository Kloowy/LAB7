#include "powerup.h"
#include "config.h"
#include <raylib.h>
#include <stdlib.h>

// Меняем ширину платформы от центра и сразу держим ее внутри экрана
// (важно, если бонус поймали вплотную к левой или правой стенке).
static void set_paddle_width(Paddle *paddle, float new_width) {
    if (!paddle) return;

    float old_width = paddle->width;
    paddle->width = new_width;
    paddle->pos.x -= (new_width - old_width) * 0.5f;

    if (paddle->pos.x < 0.0f) {
        paddle->pos.x = 0.0f;
    } else if (paddle->pos.x + paddle->width > SCREEN_WIDTH) {
        paddle->pos.x = SCREEN_WIDTH - paddle->width;
    }
}

PowerUp *powerup_create(void) {
    PowerUp *pu = calloc(1, sizeof(PowerUp));
    if (!pu) return NULL;

    pu->width = POWERUP_WIDTH;
    pu->height = POWERUP_HEIGHT;
    pu->fall_speed = POWERUP_FALL_SPEED;
    return pu;
}

void powerup_destroy(PowerUp *pu) {
    free(pu);
}

void powerup_spawn(PowerUp *pu, Vec2 origin) {
    if (!pu || pu->active) return;

    pu->pos.x = origin.x - pu->width * 0.5f;
    pu->pos.y = origin.y;

    // Не даем пикапу заспавниться наполовину за краем экрана
    if (pu->pos.x < 0.0f) pu->pos.x = 0.0f;
    if (pu->pos.x + pu->width > SCREEN_WIDTH) {
        pu->pos.x = SCREEN_WIDTH - pu->width;
    }

    pu->active = true;
}

void powerup_update(PowerUp *pu, Paddle *paddle, float dt) {
    if (!pu) return;

    // 1. Падение пикапа и проверка ловли платформой (обычный AABB)
    if (pu->active) {
        pu->pos.y += pu->fall_speed * dt;

        if (paddle) {
            bool caught =
                pu->pos.x < paddle->pos.x + paddle->width &&
                pu->pos.x + pu->width > paddle->pos.x &&
                pu->pos.y < paddle->pos.y + paddle->height &&
                pu->pos.y + pu->height > paddle->pos.y;

            if (caught) {
                pu->active = false;
                pu->effect_on = true;
                pu->timer = POWERUP_DURATION;
                set_paddle_width(paddle, paddle->base_width * PADDLE_WIDEN_FACTOR);
            }
        }

        if (pu->pos.y > SCREEN_HEIGHT) {
            pu->active = false;
        }
    }

    // 2. Тик таймера активного расширения (на паузе game_update не вызывается)
    if (pu->effect_on) {
        pu->timer -= dt;
        if (pu->timer <= 0.0f) {
            pu->effect_on = false;
            pu->timer = 0.0f;
            set_paddle_width(paddle, paddle ? paddle->base_width : 0.0f);
        }
    }
}

void powerup_reset(PowerUp *pu, Paddle *paddle) {
    if (!pu) return;

    pu->active = false;
    pu->effect_on = false;
    pu->timer = 0.0f;

    if (paddle) {
        set_paddle_width(paddle, paddle->base_width);
    }
}

void powerup_draw(const PowerUp *pu) {
    if (!pu || !pu->active) return;

    Rectangle rect = {pu->pos.x, pu->pos.y, pu->width, pu->height};
    DrawRectangleRounded(rect, 0.4f, 6, GOLD);
    DrawRectangleRoundedLinesEx(rect, 0.4f, 6, 1.5f, ORANGE);
    DrawText("+W", (int)(pu->pos.x + 8), (int)(pu->pos.y + 2), 12, BLACK);
}
