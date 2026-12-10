#ifndef GAME_H
#define GAME_H

#include "types.h"

GameState *game_create(void);
void game_destroy(GameState *game);
void game_handle_input(GameState *game);
void game_update(GameState *game, float dt);
void game_draw(const GameState *game);
void game_reset(GameState *game);

#endif