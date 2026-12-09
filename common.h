#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>


typedef struct {
    int8_t x, y;
} Vec2;

typedef struct {
	uint8_t r, g, b;
} Color;


typedef struct {
    
    Vec2 enemy_positions[16];
    uint8_t enemy_count;

    Vec2 player_pos;
    Vec2 player_dir;

    uint8_t score;
    uint8_t shot;

} Render_State;


#endif COMMON_H
