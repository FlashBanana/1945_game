#define CLOVE_SUITE_NAME UISuite
#include "clove-unit.h"
#include "UI.h"

CLOVE_TEST(initialize_and_free_ui_allocates_and_cleans_submenus)
{
    Texture2D dummyAtlas = {0};
    mainMenu mm = {0};
    mm.maxButtons = 2;

    pauseMenu pm = {0};
    pm.maxButtons = 2;

    gameOver go = {0};
    go.maxButtons = 2;

    gameScene gs = {0};
    gs.health = 100;
    gs.numLives = 3;

    characterSelectionMenu cs = {0};
    cs.maxButtons = 2;

    sprite arrow = {0};
    arrow.pos = (Vector2){ 25.0f, 50.0f };

    UI ui = initialize_UI(dummyAtlas, mm, pm, go, gs, cs, arrow);

    CLOVE_IS_TRUE(ui.mainMenu != NULL);
    CLOVE_IS_TRUE(ui.pauseMenu != NULL);
    CLOVE_IS_TRUE(ui.gameOver != NULL);
    CLOVE_IS_TRUE(ui.gameScene != NULL);
    CLOVE_IS_TRUE(ui.characterSelectionMenu != NULL);
    CLOVE_IS_TRUE(ui.arrowSprite != NULL);
    CLOVE_INT_EQ(100, ui.gameScene->health);
    CLOVE_FLOAT_EQ(25.0f, ui.arrowSprite->pos.x);

    free_UI(&ui);

    CLOVE_IS_TRUE(ui.mainMenu == NULL);
    CLOVE_IS_TRUE(ui.pauseMenu == NULL);
    CLOVE_IS_TRUE(ui.gameOver == NULL);
    CLOVE_IS_TRUE(ui.gameScene == NULL);
    CLOVE_IS_TRUE(ui.characterSelectionMenu == NULL);
    CLOVE_IS_TRUE(ui.arrowSprite == NULL);
}

CLOVE_TEST(update_ui_in_banner_state_updates_game_scene_health)
{
    UI_shown = BANNER;
    Texture2D dummyAtlas = {0};
    mainMenu mm = {0};
    pauseMenu pm = {0};
    gameOver go = {0};
    gameScene gs = {0};
    gs.health = 100;
    characterSelectionMenu cs = {0};
    sprite arrow = {0};

    UI ui = initialize_UI(dummyAtlas, mm, pm, go, gs, cs, arrow);

    Player p = {0};
    p.playerStats.health = 55.0f;

    update_UI(&ui, p);

    CLOVE_INT_EQ(55, ui.gameScene->health);

    free_UI(&ui);
}

CLOVE_TEST(free_ui_null_pointer_is_safe)
{
    free_UI(NULL);
    CLOVE_IS_TRUE(1);
}