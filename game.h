#ifndef GAME_H
#define GAME_H

#include "stdint.h"

const uint8_t MAX_ENEMY_COUNT = 8;

typedef struct {
    int8_t x, y;
} Vec2;

typedef struct {
    Vec2 pos;
    uint8_t alive;
} Enemy;

typedef struct {
    Vec2 pos;
    float heading;
    Vec2 dir;

    float last_explosion;

    uint8_t alive;
} Player;

typedef struct {
    Player player;
    Enemy enemies[MAX_ENEMY_COUNT];

    Input_State input;
} Game_State;


Game_State init_game();

void game_update(Game_State* game);

#endif GAME_H

