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
    switch game->state {
        case IN_MENU:
            // Wait for play button press
            break;
        case IN_GAME:
            // Handle button inputs
            if (game->input.buttons[0]) {
                game->player.heading += 45;
            } 
            if (game->input.buttons[1]) {
                game->player.heading -= 45;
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
            game->player.dir.x = cos(game->player.heading);
            game->player.dir.y = sin(game->player.heading);

            game->player.pos.x += game->player.dir.x;
            game->player.pos.y += game->player.dir.y;

            // Handle enemy logic
            

            // Handle shot collisions

            break;
    }
}
