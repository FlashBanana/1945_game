#ifndef PAUSEMENU_H
#define PAUSEMENU_H

#include "UI/buttons.h"
#include "constants.h"
#include "engine/spriteRenderer.h"

typedef struct
{
    Rectangle pauseMenuSize;
    Rectangle pauseMenuTex;
    button_UI* pauseMenuButtons;
    sprite arrowSprite;
    Texture2D atlas;
    int maxButtons;
}pauseMenu;

pauseMenu initialize_pause_menu(Texture2D atlas, Rectangle pauseMenuSize, Rectangle pauseMenuTex, button_UI buttons[], int maxButtons, sprite arrowSprite);

void draw_pause_menu(pauseMenu pauseSCN);

void update_pause_menu(pauseMenu* pauseSCN);

#endif