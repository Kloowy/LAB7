#ifndef POWERUP_H
#define POWERUP_H

#include "types.h"

PowerUp *powerup_create(void);
void powerup_destroy(PowerUp *pu);
void powerup_spawn(PowerUp *pu, Vec2 origin);
void powerup_update(PowerUp *pu, Paddle *paddle, float dt);
void powerup_reset(PowerUp *pu, Paddle *paddle);
void powerup_draw(const PowerUp *pu);

#endif // POWERUP_H
