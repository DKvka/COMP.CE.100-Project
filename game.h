#ifndef GAME_H
#define GAME_H

#include "stdint.h"

#include "common.h"

const uint8_t MAX_ENEMY_COUNT = 8;

typedef enum {
    IN_MENU,
    IN_GAME
} Main_State;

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
    Main_State state;

    Player player;
    Enemy enemies[MAX_ENEMY_COUNT];

    Input_State input;
} Game_State;


Game_State init_game();

void game_update(Game_State* game);

#endif GAME_H

