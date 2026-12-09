#ifndef MAINMENU_H
#define MAINMENU_H

#include "constants.h"
#include "buttons.h"
#include "engine/spriteRenderer.h"

typedef struct
{
    Rectangle menuSize;
    Rectangle menuTex;
    button_UI* menuButtons;
    sprite arrowSprite;
    Texture2D atlas;
    int maxButtons;
}mainMenu;

mainMenu initialize_main_menu(Texture2D atlas, Rectangle menuSize,Rectangle menuTex,button_UI buttons[],int maxButtons, sprite arrowSprite);

void draw_main_menu(mainMenu Menu);

void update_main_menu(mainMenu* Menu);

#endif