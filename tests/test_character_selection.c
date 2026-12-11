#define CLOVE_SUITE_NAME CharacterSelectionSuite
#include "clove-unit.h"
#include "UI/characterSelection.h"
#include <stdlib.h>

CLOVE_TEST(initialize_character_menu_copies_buttons_and_sets_fields)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyAtlas = {0};
    Rectangle menuSize = { 0.0f, 0.0f, 400.0f, 300.0f };
    Rectangle menuTex = { 0.0f, 0.0f, 100.0f, 100.0f };

    button_UI buttons[2] = {0};
    buttons[0].button.pos = (Vector2){ 10.0f, 20.0f };
    buttons[0].button.sprite = (Rectangle){ 0.0f, 0.0f, 32.0f, 32.0f };
    buttons[1].button.pos = (Vector2){ 50.0f, 20.0f };
    buttons[1].button.sprite = (Rectangle){ 32.0f, 0.0f, 32.0f, 32.0f };

    characterSelectionMenu menu = initialize_character_menu(dummyAtlas, menuSize, menuTex, buttons, 2);

    CLOVE_INT_EQ(2, menu.maxButtons);
    CLOVE_IS_TRUE(menu.characterMenuButtons != NULL);
    CLOVE_FLOAT_EQ(10.0f, menu.characterMenuButtons[0].button.pos.x);
    CLOVE_FLOAT_EQ(20.0f, menu.characterMenuButtons[0].button.pos.y);
    CLOVE_FLOAT_EQ(50.0f, menu.characterMenuButtons[1].button.pos.x);
    CLOVE_FLOAT_EQ(32.0f, menu.characterMenuButtons[1].button.sprite.x);

    free(menu.characterMenuButtons);
}