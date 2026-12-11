/** @file score.cpp
 *
 * @brief Current score and high score.
 */

#include "score.h"

// Placeholder scores until scoring is implemented
static uint16_t current_score_u16 = 1234U;
static uint16_t highscore_u16 = 5678U;

/*!
 * @brief Current score
 */
uint16_t score_get(void)
{
    return current_score_u16;
}

/*!
 * @brief Current highscore
 */
uint16_t score_get_highscore(void)
{
    return highscore_u16;
}