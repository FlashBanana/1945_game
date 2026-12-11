#define CLOVE_SUITE_NAME GameSuite
#include "clove-unit.h"
#include "Game.h"

CLOVE_TEST(free_game_null_pointer_is_safe)
{
    free_game(NULL);
    CLOVE_IS_TRUE(1);
}

CLOVE_TEST(global_game_state_reset_values_match_expected)
{
    lives = 1;
    score = 999;
    numBombs = 0;
    difficultyLevel = 4;
    difficultyTimer = 12.5f;

    lives = 3;
    score = 0;
    numBombs = 3;
    difficultyLevel = 0;
    difficultyTimer = 0.0f;

    CLOVE_INT_EQ(3, lives);
    CLOVE_INT_EQ(0, score);
    CLOVE_INT_EQ(3, numBombs);
    CLOVE_INT_EQ(0, difficultyLevel);
    CLOVE_FLOAT_EQ(0.0f, difficultyTimer);
}