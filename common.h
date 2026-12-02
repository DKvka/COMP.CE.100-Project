#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

typedef struct {
    uint8_t x, y;
} Vec2;


typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Color;


typedef struct {
    uint8_t reload_state;


} Render_State;

#endif
