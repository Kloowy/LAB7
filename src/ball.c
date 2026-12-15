#include "ball.h"
#include "config.h"
#include<raylib.h>
#include<math.h>
#include<stdlib.h>
Ball *ball_create(void) {
    Ball *ball = calloc(1,sizeof(Ball));
    if (ball == NULL) {
        return NULL;
    }
    ball->radius=BALL_RADIUS;
    ball->speed=BALL_SPEED;
    ball->attached=true;
    return ball;
}
void ball_destroy(Ball *ball) {
    free(ball);
}
bool ball_update(Ball *ball, const Paddle *paddle, float dt) {
    if (ball->attached==true) {
        ball->pos.x=paddle->pos.x+paddle->width/2.0f;
        ball->pos.y=paddle->pos.y-ball->radius-1.0f;
        return false;
    }
    else if (ball->attached==false) {
        ball->pos.x+=ball->vel.x*dt;
        ball->pos.y+=ball->vel.y*dt;
    }
    if (ball->pos.x-ball->radius<0.0f) {
        ball->pos.x=ball->radius;
        ball->vel.x=fabsf(ball->vel.x);
    }
    if (ball->pos.x+ball->radius>SCREEN_WIDTH) {
        ball->pos.x=SCREEN_WIDTH-ball->radius;
        ball->vel.x=-fabsf(ball->vel.x);
    }
    if (ball->pos.y-ball->radius<PLAY_TOP) {
        ball->pos.y=PLAY_TOP+ball->radius;
        ball->vel.y=fabsf(ball->vel.y);
    }
    Vector2 center = {ball->pos.x,ball->pos.y,};
    Rectangle rect= {paddle->pos.x,paddle->pos.y,paddle->width,paddle->height};
    if (ball->vel.y>0.0f&&CheckCollisionCircleRec(center,ball->radius,rect)) {
        float paddleCenter=paddle->pos.x+paddle->width/2.0f;
        float hitoffset=(ball->pos.x-paddleCenter)/(paddle->width/2.0f);
        if (hitoffset>1) {hitoffset=1;}
        if (hitoffset<-1) {hitoffset=-1;}
        float new_angle=hitoffset*BALL_MAX_BOUNCE_ANGLE*DEG2RAD;
        ball->vel.x=ball->speed*sinf(new_angle);
        ball->vel.y=-ball->speed*cosf(new_angle);
        ball->pos.y=paddle->pos.y-ball->radius-1.0f;
    }
    if (ball->pos.y-ball->radius>SCREEN_HEIGHT) {
        return true;
    }
    return false;
}
void ball_reset(Ball *ball, const Paddle *paddle) {
    ball->attached=true;
    ball->vel.x=0.0f;
    ball->vel.y=0.0f;
    ball->pos.x=paddle->pos.x+paddle->width/2.0f;
    ball->pos.y=paddle->pos.y-ball->radius-1.0f;
}
void ball_launch(Ball *ball) {
    float angle=45.0f*DEG2RAD;
    ball->attached=false;
    ball->vel.x=ball->speed*sinf(angle);
    ball->vel.y=-ball->speed*cosf(angle);
}
void ball_draw( const Ball *ball) {
Vector2 center = {ball->pos.x,ball->pos.y,};
    DrawCircleV(center,ball->radius,WHITE);
}