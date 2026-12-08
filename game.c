#include "game.h"

Game_State init_game() {
    return Game_State {
        state = IN_MENU;

        player = {};
        enemies = {};

        input_state = {};
    };
}

void game_update(Game_State* game) {
    static const Vec2 DIRS[8] = {
        {1, 0}, {1, 1}, {0, 1}, {-1, 1},
        {-1, 0}, {-1, -1}, {0, -1}, {1, -1},
    };
    
    switch (game->state) {
        case IN_MENU:
            // Wait for play button press
            break;
        case IN_GAME:
            // Handle button inputs
            if (game->input.buttons[0]) {
                game->player.heading = (game->player.heading + 1) & 7; // spsc trick strikes
            }
            if (game->input.buttons[1]) {
                game->player.heading = (game->player.heading - 1) & 7; // spsc trick strikes again
            }
            if (game->input.buttons[2]) {

            }
            if (game->input.buttons[3]) {

            }
            // Handle switch inputs
            if (game->input.switches[0]) {

            }
            if (game->input.switches[1]) {

            }

            // Handle player logic
            game->player.dir.x = roundf(cosf(game->player.heading));
            game->player.dir.y = roundf(sinf(game->player.heading));

            Vec2 d = DIRS[game->player.heading];
            game->player.pos.x += d.x;
            game->player.pos.y += d.y;

            // Handle enemy logic
            

            // Handle shot collisions

            break;
    }
}
