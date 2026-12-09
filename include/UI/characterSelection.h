#ifndef CHARACTERSELECTION_H
#define CHARACTERSELECTION_H

#include "engine/spriteRenderer.h"
#include "UI/buttons.h"
#include "constants.h"

typedef struct
{
    Rectangle characterMenuSize;
    Rectangle characterMenuTex;
    Texture2D atlas;
    button_UI* characterMenuButtons;
    int maxButtons;
}characterSelectionMenu;

characterSelectionMenu initialize_character_menu(Texture2D atlas, Rectangle characterMenuSize,Rectangle characterMenuTex,button_UI buttons[],int maxButtons);

void draw_character_selection(characterSelectionMenu Menu);

void update_character_selection(characterSelectionMenu* Menu, sprite* arrowSprite);

#endif