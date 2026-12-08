#include "game.h"

Game_State init_game(void) {
    return (Game_State){ .state = IN_MENU, .player.dir = {1, 1};
}

static const Vec2 PATH[] = {
    {7,0}, {6,0}, {5,0}, {4,0}, {3,0}, {2,0}, {1,0},
    {1,1}, {1,2},
    {2,2}, {3,2}, {4,2}, {5,2}, {6,2}, {7,2},
    {7,3}, {7,4}, {7,5},
    {6,5}, {5,5},
    {5,4}, {4,4}, {3,4},
    {3,5},
};

enum {
    PATH_LEN = sizeof PATH / sizeof PATH[0],
    ENEMY_MOVE_MS = 500,
    SPAWN_GAP = 3,
};

static void enemies_update(Game_State* game) {
    if (++game->enemy_ticks < ENEMY_MOVE_TICKS) return;
    game->enemy_ticks = 0;

    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        Enemy* e = &game->enemies[i];
        if (e->alive && ++e->step >= PATH_LEN) {
            e->alive = 0;
            if (game->base_hp) game->base_hp--;
        }
    }

    if (game->spawn_cd) {
        game->spawn_cd--;
        return;
    }

    for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
        if (!game->enemies[i].alive) {
            game->enemies[i] = (Enemy){ .alive = 1 };
            game->spawn_cooldown = SPAWN_GAP - 1;
            break;
        }
    }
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
            game->player.dir = DIRS[game->player.heading];

            Vec2 d = DIRS[game->player.heading];
            game->player.pos.x += d.x;
            game->player.pos.y += d.y;

            // Handle enemy logic
            enemies_update(game)

            // Handle shot collisions

            break;
    }
}
