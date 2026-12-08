#include <raylib.h>

int main(void) {
    InitWindow(800, 450, "LAB7 - raylib test");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("raylib works!", 300, 200, 24, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}