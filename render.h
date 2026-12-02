#ifndef RENDER_H
#define RENDER_H






void draw_menu();

void draw_frame(Render_State r_state);

void render_column(uint8_t x);

void draw_reload(uint8_t reload_state);

void draw_enemy(Vec2 enemy_pos);

void draw_player(Vec2 player_pos, uint8_t player_dir);

void draw_score(uint8_t score);

#endif RENDER_H