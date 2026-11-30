#include "Pixel.h"

Render_State init_rendering() {

}
void draw_board()

void render_column(uint8_t x) {
	for (uint8_t x = 0; x < 8; x++) {
		run(x);	
		open_line(x);
	}
}