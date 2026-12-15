#ifndef PADDLE_H
#define PADDLE_H
#include "types.h"

Paddle *paddle_create(void);
void paddle_destroy(Paddle *paddle);
void paddle_update(Paddle *paddle, float dt);
void paddle_draw( const Paddle *paddle);
void paddle_reset(Paddle *paddle);

#endif
