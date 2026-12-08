#ifndef GAME_H
#define GAME_H

typedef enum {
    STATE_LOBBY,
    STATE_GAME,
    STATE_ROUTEPLANNER,
    STATE_GAME_OVER
} GameState_t;

void game_init();
void game_update();
void game_reset();

#endif // GAME_H