#define CLOVE_SUITE_NAME GameOverSuite
#include "clove-unit.h"
#include "UI/gameOver.h"
#include <stdlib.h>

CLOVE_TEST(initialize_game_over_copies_buttons_and_arrow)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyAtlas = {0};
    sprite bgSprite = {0};
    sprite arrow = {0};
    arrow.pos = (Vector2){ 50.0f, 100.0f };
    arrow.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };

    button_UI buttons[2] = {0};
    buttons[0].button.pos = (Vector2){ 80.0f, 100.0f };
    buttons[0].button.sprite = (Rectangle){ 0.0f, 0.0f, 120.0f, 32.0f };
    buttons[0].button.scale = 1.0f;

    buttons[1].button.pos = (Vector2){ 80.0f, 150.0f };
    buttons[1].button.sprite = (Rectangle){ 0.0f, 32.0f, 120.0f, 32.0f };
    buttons[1].button.scale = 1.0f;

    sprite scoreSprite = {0};
    scoreSprite.pos = (Vector2){120.0f, 150.0f};
    scoreSprite.sprite = (Rectangle){0.0f, 45.0f, 130.0f, 90.0f};
    scoreSprite.scale = 1.0f;

    gameOver scn = initialize_game_over(dummyAtlas, bgSprite,scoreSprite, buttons, 2, arrow);

    CLOVE_INT_EQ(2, scn.maxButtons);
    CLOVE_IS_TRUE(scn.gameOverButtons != NULL);
    CLOVE_FLOAT_EQ(50.0f, scn.arrowSprite.pos.x);
    CLOVE_FLOAT_EQ(100.0f, scn.arrowSprite.pos.y);
    CLOVE_FLOAT_EQ(80.0f, scn.gameOverButtons[0].button.pos.x);
    CLOVE_FLOAT_EQ(150.0f, scn.gameOverButtons[1].button.pos.y);

    free(scn.gameOverButtons);
}