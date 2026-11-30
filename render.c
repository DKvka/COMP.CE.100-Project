#include "Pixel.h"

void render_frame() {
	for (uint8_t x = 0; x < 8; x++) {
		run(x);	
		open_line(x);
	}
}