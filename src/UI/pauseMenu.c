#include "UI/pauseMenu.h"

pauseMenu initialize_pause_menu(Texture2D atlas, Rectangle pauseMenuSize, Rectangle pauseMenuTex, button_UI buttons[], int maxButtons, sprite arrowSprite)
{
    pauseMenu pauseMenu = {
        .pauseMenuSize = pauseMenuSize,
        .pauseMenuTex = pauseMenuTex,
        .pauseMenuButtons = (button_UI*)malloc(sizeof(maxButtons) * sizeof(button_UI)),
        .maxButtons = maxButtons,
        .atlas = atlas,
        .arrowSprite = arrowSprite
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = get_scaled_rect(buttons[i].button.sprite,0);
        update_scaled_sprite_pos(&buttons[i].button,buttons[i].button.pos);
        pauseMenu.pauseMenuButtons[i] = buttons[i];
    }
    return pauseMenu;
}

void draw_pause_menu(pauseMenu pauseSCN)
{
    for(int i = 0; i < pauseSCN.maxButtons; i++)
    {
        DrawTexturePro(pauseSCN.atlas,pauseSCN.pauseMenuButtons[i].button.sprite,pauseSCN.pauseMenuButtons[i].button.scaledRect,VectorZero,0,WHITE);
    }
    // DRAWING ARROW
    DrawTextureRec(pauseSCN.atlas,pauseSCN.arrowSprite.sprite,pauseSCN.arrowSprite.pos,WHITE);
}

void update_pause_menu(pauseMenu* pauseSCN)
{
    for(int i = 0; i < pauseSCN->maxButtons; i++)
    {
        check_button(&pauseSCN->arrowSprite,&pauseSCN->pauseMenuButtons[i]);
    }
}