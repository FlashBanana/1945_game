#define CLOVE_SUITE_NAME PauseMenuSuite
#include "clove-unit.h"
#include "UI/pauseMenu.h"
#include <stdlib.h>

CLOVE_TEST(initialize_pause_menu_sets_fields_and_copies_buttons)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyAtlas = {0};
    Rectangle menuSize = { 0.0f, 0.0f, 400.0f, 300.0f };
    Rectangle menuTex = { 0.0f, 0.0f, 120.0f, 90.0f };

    sprite arrow = {0};
    arrow.pos = (Vector2){ 40.0f, 90.0f };
    arrow.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };

    button_UI buttons[2] = {0};
    buttons[0].button.pos = (Vector2){ 70.0f, 90.0f };
    buttons[0].button.sprite = (Rectangle){ 0.0f, 0.0f, 120.0f, 30.0f };
    buttons[1].button.pos = (Vector2){ 70.0f, 140.0f };
    buttons[1].button.sprite = (Rectangle){ 0.0f, 30.0f, 120.0f, 30.0f };

    pauseMenu menu = initialize_pause_menu(dummyAtlas, menuSize, menuTex, buttons, 2, arrow);

    CLOVE_INT_EQ(2, menu.maxButtons);
    CLOVE_IS_TRUE(menu.pauseMenuButtons != NULL);
    CLOVE_FLOAT_EQ(40.0f, menu.arrowSprite.pos.x);
    CLOVE_FLOAT_EQ(90.0f, menu.arrowSprite.pos.y);
    CLOVE_FLOAT_EQ(70.0f, menu.pauseMenuButtons[0].button.pos.x);
    CLOVE_FLOAT_EQ(140.0f, menu.pauseMenuButtons[1].button.pos.y);
    CLOVE_FLOAT_EQ(30.0f, menu.pauseMenuButtons[1].button.sprite.y);

    free(menu.pauseMenuButtons);
}