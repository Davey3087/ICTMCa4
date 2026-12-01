#include "score.h"

// Placeholder scores untill score is actually implemented
static uint16_t current_score = 1234;
static uint16_t highscore = 5678;

uint16_t score_get(void)
{
    return current_score;
}

uint16_t score_get_highscore(void)
{
    return highscore;
}