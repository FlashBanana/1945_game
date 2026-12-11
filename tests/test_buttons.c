#define CLOVE_SUITE_NAME ButtonsSuite
#include "clove-unit.h"
#include "UI/buttons.h"
#include "Game.h"

CLOVE_TEST(get_button_bounds_returns_scaledRect)
{
    button_UI btn = {0};
    btn.button.scaledRect = (Rectangle){ 30.0f, 45.0f, 120.0f, 40.0f };

    Rectangle bounds = get_button_bounds(&btn);

    CLOVE_FLOAT_EQ(30.0f, bounds.x);
    CLOVE_FLOAT_EQ(45.0f, bounds.y);
    CLOVE_FLOAT_EQ(120.0f, bounds.width);
    CLOVE_FLOAT_EQ(40.0f, bounds.height);
}

CLOVE_TEST(go_to_char_selection_sets_ui_state)
{
    UI_shown = BANNER;
    button_UI btn = {0};

    go_to_char_selection(&btn);

    CLOVE_INT_EQ(CHARACTERSELECTION, UI_shown);
}

CLOVE_TEST(resume_game_sets_ui_state_to_banner)
{
    UI_shown = CHARACTERSELECTION;
    button_UI btn = {0};

    resume_game(&btn);

    CLOVE_INT_EQ(BANNER, UI_shown);
}

CLOVE_TEST(select_character_updates_player_sprite_and_returns_to_banner)
{
    UI_shown = CHARACTERSELECTION;
    Game game = {0};
    Rectangle chosenSprite = { 64.0f, 128.0f, 32.0f, 32.0f };

    button_UI btn = {0};
    btn.gameData = &game;
    btn.button.sprite = chosenSprite;

    select_character(&btn);

    CLOVE_FLOAT_EQ(64.0f, game.Player.playerStats.spriteInfo.sprite.x);
    CLOVE_FLOAT_EQ(128.0f, game.Player.playerStats.spriteInfo.sprite.y);
    CLOVE_FLOAT_EQ(32.0f, game.Player.playerStats.spriteInfo.sprite.width);
    CLOVE_FLOAT_EQ(32.0f, game.Player.playerStats.spriteInfo.sprite.height);
    CLOVE_INT_EQ(BANNER, UI_shown);
}