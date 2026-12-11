#ifndef GAME_H
#define GAME_H

typedef enum
{
    STATE_LOBBY = 0,
    STATE_GAME,
    STATE_ROUTEPLANNER,
    STATE_GAME_OVER
} game_state_t;

void game_init(void);
void game_update(void);
void game_reset(void);

#endif /* GAME_H */