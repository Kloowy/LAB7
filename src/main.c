#include <raylib.h>
#include "config.h"
#include "paddle.h"
#include "ball.h"
int main(void) {
    InitWindow(800, 450, "Breakout");
    SetTargetFPS(60);
    Paddle *paddle=paddle_create();
    if (paddle == NULL) {
        CloseWindow();
        return 1;
    }
    Ball *ball=ball_create();
    if (ball == NULL) {
        CloseWindow();
        return 1;
    }
    while (!WindowShouldClose()) {
        float dt=GetFrameTime();
        paddle_update(paddle,dt);
        if (ball->attached &&IsKeyPressed(KEY_SPACE)) {
            ball_launch(ball);
        }
       if (ball_update(ball,paddle,dt)==true) {
           ball_reset(ball,paddle);
       }
        else {
            ball_update(ball,paddle,dt);
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        ball_draw(ball);
        paddle_draw(paddle);
        EndDrawing();
    }
    paddle_destroy(paddle);
    CloseWindow();
    return 0;
}