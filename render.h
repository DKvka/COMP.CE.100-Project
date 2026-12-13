#ifndef RENDER_H
#define RENDER_H

#include "common.h"




void render();

void draw_menu(uint8_t score);

void draw_frame(Render_State r_state);

void render_column(uint8_t x);


void draw_enemy(Vec2 enemy_pos);

void draw_shot(Vec2 d, Vec2 p);

void draw_board();

void draw_player(Vec2 player_pos, Vec2 player_dir);

void draw_score(uint8_t score);

#endif RENDER_H
