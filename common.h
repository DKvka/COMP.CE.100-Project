#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

typedef struct {
    int8_t x, y;
} Vec2;




typedef struct {
    // rstate = 0, basic
    uint8_t reload_state;
    
    Vec2 enemy_positions[16];
    uint8_t enemy_count;

    Vec2 player_pos;
    uint8_t player_dir;

    uint8_t score;

} Render_State;

Render_State create_render_state_from_game_state(Game_State* game);

#endif
