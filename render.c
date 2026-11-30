#include "Pixel.h"
#include "render.h"

Render_State init_rendering() {

}
void draw_frame(Render_State r_state) {
    draw_board();
    draw_reload();

    for (uint8_t i = 0; i< 
        sizeof(r_state.enemy_positions)/ sizeof(r_state.enem) )
}

void render_column(uint8_t x) {
	for (uint8_t x = 0; x < 8; x++) {
		run(x);	
		open_line(x);
	}
}

void draw_board() {

}
void draw_reload(uint8_t reload_state)
{

}

void draw_enemy(Vec2 enemy_pos)
{
}
