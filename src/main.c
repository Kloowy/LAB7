#include "raylib.h"
#include "config.h"
#include "game.h"

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Breakout");
    SetTargetFPS(TARGET_FPS);

    GameState *game = game_create();
    if (!game) {
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > MAX_DT) dt = MAX_DT;

        game_handle_input(game);
        game_update(game, dt);

        BeginDrawing();
        ClearBackground(BLACK);
        game_draw(game);
        EndDrawing();
    }

    game_destroy(game);
    CloseWindow();
    return 0;
}
