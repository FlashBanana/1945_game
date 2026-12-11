#define CLOVE_SUITE_NAME MainMenuSuite
#include "clove-unit.h"
#include "UI/mainMenu.h"
#include <stdlib.h>

CLOVE_TEST(initialize_main_menu_sets_fields_and_copies_buttons)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyAtlas = {0};
    Rectangle menuSize = { 0.0f, 0.0f, 800.0f, 600.0f };
    Rectangle menuTex = { 0.0f, 0.0f, 200.0f, 150.0f };

    sprite arrow = {0};
    arrow.pos = (Vector2){ 60.0f, 120.0f };
    arrow.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };

    button_UI buttons[2] = {0};
    buttons[0].button.pos = (Vector2){ 100.0f, 120.0f };
    buttons[0].button.sprite = (Rectangle){ 0.0f, 0.0f, 140.0f, 36.0f };
    buttons[1].button.pos = (Vector2){ 100.0f, 180.0f };
    buttons[1].button.sprite = (Rectangle){ 0.0f, 36.0f, 140.0f, 36.0f };

    sprite iconSprite = {0};
    iconSprite.pos = (Vector2){120.0f, 150.0f};
    iconSprite.sprite = (Rectangle){0.0f, 45.0f, 130.0f, 90.0f};
    iconSprite.scale = 1.0f;

    mainMenu menu = initialize_main_menu(dummyAtlas, menuSize, menuTex, buttons, 2, arrow,iconSprite);

    CLOVE_INT_EQ(2, menu.maxButtons);
    CLOVE_IS_TRUE(menu.menuButtons != NULL);
    CLOVE_FLOAT_EQ(60.0f, menu.arrowSprite.pos.x);
    CLOVE_FLOAT_EQ(120.0f, menu.arrowSprite.pos.y);
    CLOVE_FLOAT_EQ(100.0f, menu.menuButtons[0].button.pos.x);
    CLOVE_FLOAT_EQ(180.0f, menu.menuButtons[1].button.pos.y);
    CLOVE_FLOAT_EQ(36.0f, menu.menuButtons[1].button.sprite.y);

    free(menu.menuButtons);
}