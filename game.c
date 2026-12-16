#include "game.h"

Game_State init_game(void) {
    return (Game_State){ .state = IN_MENU };
}

static void start_game(Game_State* game) {
    *game = (Game_State){
    	.state = IN_GAME,
    	.base_hp = 3,
		.player.dir = {0, -1},
		.player.pos = {3,4 },
		.player.heading = 6
    };
}

static const Vec2 PATH[] = {
    {7,0}, {6,0}, {5,0}, {4,0}, {3,0}, {2,0}, {1,0}, {0, 0},
    {0,1}, {0,2},
    {1, 2}, {2,2}, {3,2}, {4,2}, {5,2}, {6,2}, {7,2},
    {7,3}, {7,4},
    {6,4}, {5,4},
    {5,5}, {5, 6},
    {4, 6}, {3, 6}
};

enum {
    PATH_LEN = sizeof(PATH) / sizeof(PATH[0]),
    ENEMY_MOVE_TICKS = 5,
	PLAYER_MOVE_TICKS = 10,
    SPAWN_GAP = 3,
};

static void update_enemies(Game_State* game) {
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
            game->spawn_cd = SPAWN_GAP - 1;
            break;
        }
    }
}

static void check_shot(Game_State* game) {
    Vec2 p = game->player.pos;
    Vec2 d = game->player.dir;

    for (p.x += d.x, p.y += d.y;
         p.x >= 0 && p.x < 8 && p.y >= 0 && p.y < 8;
         p.x += d.x, p.y += d.y) {
        for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
            Enemy* e = &game->enemies[i];
            if (e->alive && PATH[e->step].x == p.x && PATH[e->step].y == p.y) {
                e->alive = 0;
                game->score++;
            }
        }
    }
}

Render_State create_render_state_from_game_state(Game_State* game) {
    Render_State newRState = {0};
    uint8_t enemy_cnt = 0;
    Vec2 enemy_poses[16] = {0};

    Enemy enemies[MAX_ENEMY_COUNT];
    memcpy(enemies, game->enemies, sizeof(game->enemies));
    for (uint8_t i = 0; i < MAX_ENEMY_COUNT; i++) {
        if (enemies[i].alive) {
            enemy_poses[enemy_cnt++] = PATH[enemies[i].step];
        }
    }
    newRState.enemy_count = enemy_cnt;
    newRState.player_pos = game->player.pos;
    newRState.player_dir = game->player.dir;
    memcpy(newRState.enemy_positions, enemy_poses, sizeof(enemy_poses));
    newRState.score = game->score;
    newRState.shot = game->shot;


    return newRState;

}

Render_State game_update(Game_State* game) {
    static const Vec2 DIRS[8] = {
        {1, 0}, {1, 1}, {0, 1}, {-1, 1},
        {-1, 0}, {-1, -1}, {0, -1}, {1, -1},
    };

    
    switch (game->state) {
        case IN_MENU:
            // Wait for play button press
            if (game->input.buttons[0]) start_game(game);
            break;
        case IN_GAME: {
            game->shot = 0;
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
                game->shot = 1;
            }
            // Handle switch inputs
            if (game->input.switches[0]) {

            }
            if (game->input.switches[1]) {

            }

            // Handle player logic
            if (++game->player_ticks > PLAYER_MOVE_TICKS) {
            	game->player_ticks = 0;

            	Vec2 d = DIRS[game->player.heading];

				game->player.dir = d;
				if (!(game->player.pos.x + d.x > 7 || game->player.pos.x + d.x < 0 || game->player.pos.y + d.y > 7 || game->player.pos.y + d.y < 0 ) ) {
					game->player.pos.x += d.x;
					game->player.pos.y += d.y;
				}
            }
            
            // Handle enemy logic
            update_enemies(game);
            if (!game->base_hp) game->state = IN_MENU;
            if (game->score > 7) game->state = IN_MENU;

            // Handle shot collisions
            if (game->shot) check_shot(game);

            break;
        }
    }

    return create_render_state_from_game_state(game);
}
