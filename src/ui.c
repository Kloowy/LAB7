#include "ui.h"
#include "config.h"
#include <raylib.h>

static void draw_centered_text(const char *text, int y, int font_size, Color color) {
    int width = MeasureText(text, font_size);
    DrawText(text, (SCREEN_WIDTH - width) / 2, y, font_size, color);
}

void ui_draw_hud(const GameState *game) {
    if (!game) return;

    DrawRectangle(0, 0, SCREEN_WIDTH, HUD_HEIGHT, (Color){20, 22, 28, 255});
    DrawLine(0, HUD_HEIGHT, SCREEN_WIDTH, HUD_HEIGHT, DARKGRAY);

    DrawText(TextFormat("Score: %d", game->score), 16, 10, 20, RAYWHITE);
    DrawText(TextFormat("Lives: %d", game->lives), 210, 10, 20, RAYWHITE);
    DrawText(TextFormat("Level: %d/%d", game->current_level + 1, TOTAL_LEVELS), 360, 10, 20, SKYBLUE);

    if (game->powerup && game->powerup->effect_on) {
        DrawText(TextFormat("WIDE %.1fs", game->powerup->timer), 540, 10, 20, GOLD);
    }

    if (game->test_mode) {
        DrawText("[TEST]", SCREEN_WIDTH - 90, 10, 20, LIME);
        if (game->screen == STATE_PLAYING) {
            draw_centered_text(
                "TEST MODE: [U] PowerUp | [L] -1 Life | [K] Next Level | [1-3] Level | [B] +100",
                SCREEN_HEIGHT - 24,
                14,
                LIME
            );
        }
    }
}

void ui_draw(const GameState *game) {
    if (!game) return;

    if (game->screen == STATE_START) {
        draw_centered_text("BREAKOUT", 150, 56, RAYWHITE);
        draw_centered_text("Controls: A/D or Arrows - Move | SPACE - Launch", 250, 20, LIGHTGRAY);
        draw_centered_text("P - Pause | R - Restart | T - Test Mode", 285, 20, LIGHTGRAY);
        draw_centered_text("Press ENTER or SPACE to Start", 370, 26, GOLD);
        return;
    }

    // В остальных состояниях рисуем верхний HUD поверх игрового поля
    ui_draw_hud(game);

    if (game->screen == STATE_PAUSED) {
        DrawRectangle(0, HUD_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - HUD_HEIGHT, (Color){0, 0, 0, 150});
        draw_centered_text("PAUSED", 230, 48, RAYWHITE);
        draw_centered_text("P - Resume    |    R - Restart", 300, 22, LIGHTGRAY);
    } else if (game->screen == STATE_GAME_OVER) {
        DrawRectangle(0, HUD_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - HUD_HEIGHT, (Color){0, 0, 0, 180});
        draw_centered_text("GAME OVER", 210, 52, RED);
        draw_centered_text(TextFormat("Final Score: %d", game->score), 285, 28, RAYWHITE);
        draw_centered_text("Press R or ENTER to Restart", 345, 22, LIGHTGRAY);
    } else if (game->screen == STATE_WIN) {
        DrawRectangle(0, HUD_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - HUD_HEIGHT, (Color){0, 0, 0, 180});
        draw_centered_text("YOU WIN!", 210, 52, GOLD);
        draw_centered_text(TextFormat("Final Score: %d", game->score), 285, 28, RAYWHITE);
        draw_centered_text("Press R or ENTER to Play Again", 345, 22, LIGHTGRAY);
    }
}
