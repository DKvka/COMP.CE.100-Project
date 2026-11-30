#ifndef GAME_H
#define GAME_H

#include "stdint.h"

const uint8_t MAX_ENEMY_COUNT = 3;

typedef struct {
    uint8_t x, y;
} Position;

typedef struct {
    Position pos;
    uint8_t alive;
} Enemy;

typedef struct {
    Position player_pos;
    Enemy enemies[MAX_ENEMY_COUNT];

    Input_State input;
} Game_State;


Game_State init_game();

void game_update(Game_State* game);

#endif GAME_H

