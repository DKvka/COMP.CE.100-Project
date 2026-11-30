#ifndef RENDER_H
#define RENDER_H



typedef struct {
    uint8_t reload_state;


} Render_State


Render_State init_rendering();
void render_column(uint8_t x);

void draw_reload(uint8_t reload_state);

void draw_enemy(Vec2 enemy_pos);

void draw_missile(Vec2 missile_pos, Vec2 missile_dir)

#endif RENDER_H