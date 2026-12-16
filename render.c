#include "Pixel.h"
#include "common.h"
#include "render.h"


#define BLACK   (Color){0,   0,   0}
#define RED     (Color){255, 0,   0}
#define GREEN   (Color){0,   255, 0}
#define BLUE    (Color){0,   0,   254}
#define ORANGE  (Color){255, 128, 0}
#define WHITE   (Color){255, 255, 255}
#define YELLOW (Color){255, 255, 0}
#define CYAN    (Color){0,   255, 255}
#define MAGENTA (Color){255, 0,   255}

Color game_board[8][8] = {
    { BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE  },
    { BLUE,   BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLACK },
    { BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE,   BLUE  },
    { BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLUE  },
    { BLACK,  BLACK,  BLACK,  BLACK,  BLACK,  BLUE,   BLUE,   BLUE  },
    { BLACK,  ORANGE, BLACK,  ORANGE, BLACK,  BLUE,   BLACK,  BLACK },
    { BLACK,  ORANGE, ORANGE, ORANGE, BLUE,   BLUE,   BLACK,  BLACK },
    { GREEN,  GREEN,  GREEN,  GREEN,  GREEN,  GREEN,  GREEN,  GREEN }
};
int shotTimer = 0;
uint8_t current_render_col = 0;
uint8_t IN_GAME = 0;

void render(Render_State r_state) {
	if (r_state.shot && current_render_col == 0 && IN_GAME) {
		draw_shot(r_state.player_dir, r_state.player_pos);
	}
	render_column(current_render_col);
	current_render_col = (current_render_col + 1) & 7;
}
void draw_menu(uint8_t score) {
	IN_GAME = 0;
    clear_dots();

    SetPixel(5, 1, RED);
    SetPixel(5, 2, YELLOW);
    SetPixel(5, 3, ORANGE);

    SetPixel(3, 4, CYAN);
    SetPixel(5, 4, CYAN);
    SetPixel(7, 4, CYAN);

    SetPixel(4, 5, GREEN);
    SetPixel(6, 5, GREEN);

    SetPixel(5, 6, BLUE);

    uint8_t row = 7;
    for (uint8_t i = 0; i < score; i++) {
        SetPixel(0, row--, ORANGE);
    }

}

void draw_frame(Render_State r_state) {
	IN_GAME = 1;
    clear_dots();

    draw_board();
    draw_score(r_state.score);

    for (uint8_t i = 0; i < r_state.enemy_count; i++ ) {
        draw_enemy(r_state.enemy_positions[i]);
    }

    draw_player(r_state.player_pos, r_state.player_dir);
    if (r_state.shot && shotTimer == 0) {
        shotTimer += 10;
    }

}

void draw_shot(Vec2 d, Vec2 p) {
    Color color = BLACK;
    color.r = (shotTimer) * 25;
    color.b = (shotTimer--) * 25;
    for (p.x += d.x, p.y += d.y;
        p.x >= 0 && p.x < 8 && p.y >= 0 && p.y < 8;
        p.x += d.x, p.y += d.y) {
        SetPixel(p.x, p.y, color);
    }
}

void render_column(uint8_t x) {
	open_line(8);
    run(x);	
    open_line(x);
}

void draw_board() {

    for (uint8_t x = 0; x < 8; x++) {
        for (uint8_t y = 0; y < 8; y++) {
            SetPixel(x, y, game_board[y][x]);
        }
    }

}

void draw_enemy(Vec2 enemy_pos) {
    SetPixel(enemy_pos.x, enemy_pos.y, RED);
}

void draw_player(Vec2 player_pos, Vec2 player_dir)
{
    uint8_t x = player_pos.x;
    uint8_t y = player_pos.y;

    SetPixel(x, y, MAGENTA);
    SetPixel(x - player_dir.x, y - player_dir.y, YELLOW);
}

void draw_score(uint8_t score) {
    if (score > 0) SetPixel(6, 6, YELLOW);
    if (score > 1) SetPixel(7, 6, YELLOW);
    if (score > 2) SetPixel(6, 5, YELLOW);
    if (score > 3) SetPixel(7, 5, YELLOW);
    
    if (score > 4) SetPixel(6, 6, MAGENTA);
    if (score > 5) SetPixel(7, 6, MAGENTA);
    if (score > 6) SetPixel(6, 5, MAGENTA);
    if (score > 7) SetPixel(7, 5, MAGENTA);
}
