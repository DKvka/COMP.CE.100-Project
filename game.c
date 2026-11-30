#include "game.h"

Game_State init_game() {
    return Game_State {
        player_pos = 0;
        enemy_positions = {};

        input_state = {};
    };
}

void game_update(Game_State* game) {
     if game->input.buttons[0] {

     } 
     if game->input.buttons[1] {

     }
     if game->input.buttons[2] {

     }
     if game->input.buttons[3] {

     }

     if game->input.switches[0] {

     }
     if game->input.switches[1] {

     }

     // Handle enemy logic
     

     // Handle shot collisions

}
