#ifndef BALL_H
#define BALL_H
#include "types.h"
Ball *ball_create(void);
void ball_destroy(Ball *ball);
void ball_draw(const Ball *ball);
void ball_reset(Ball *ball, const Paddle *paddle);
void ball_launch(Ball *ball);
bool ball_update(Ball *ball, const Paddle *paddle, float dt);
#endif