#ifndef GAME_H
#define GAME_H

#include "stdint.h"

#include "input.h"
#include "common.h"

#define MAX_ENEMY_COUNT 8

typedef enum {
    IN_MENU,
    IN_GAME
} Main_State;

typedef struct {
    uint8_t step;
    uint8_t alive;
} Enemy;

typedef struct {
    Vec2 pos;
    uint8_t heading;
    Vec2 dir;
} Player;

typedef struct {
    Main_State state;

    Player player;
    Enemy enemies[MAX_ENEMY_COUNT];
    uint8_t spawn_cd;
    uint8_t enemy_ticks;
    uint8_t player_ticks;

    uint8_t base_hp;
    uint8_t score;
    uint8_t shot;

    Input_State input;
} Game_State;


Game_State init_game();

Render_State create_render_state_from_game_state(Game_State* game);

Render_State game_update(Game_State* game);


#endif // GAME_H

