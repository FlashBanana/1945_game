#include "UI/mainMenu.h"

mainMenu initialize_main_menu(Texture2D atlas, Rectangle menuSize,Rectangle menuTex,button_UI buttons[],int maxButtons, sprite arrowSprite, sprite icon)
{
    icon.scaledRect = get_scaled_rect(icon.sprite,icon.scale);
    update_scaled_sprite_pos(&icon,icon.pos);

    mainMenu mainMenu = {
        .menuSize = menuSize,
        .menuButtons = (button_UI*)malloc(maxButtons * sizeof(button_UI)),
        .menuTex = menuTex,
        .maxButtons = maxButtons,
        .atlas = atlas,
        .arrowSprite = arrowSprite,
        .icon = icon
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = get_scaled_rect(buttons[i].button.sprite,0);
        update_scaled_sprite_pos(&buttons[i].button,buttons[i].button.pos);
        mainMenu.menuButtons[i] = buttons[i];
    }
    return mainMenu;
}

void draw_main_menu(mainMenu Menu)
{
    DrawTexturePro(Menu.atlas,Menu.icon.sprite,Menu.icon.scaledRect,VectorZero,0,WHITE);
    DrawText("MOVEMENT: W | A | S | D & ARROW KEYS // SHOOT: Z // BOMB: B",25,screenHeight - 50, 22,YELLOW);
    // DRAWING BUTTONS
    for(int i = 0; i < Menu.maxButtons; i++)
    {
        DrawTexturePro(Menu.atlas,Menu.menuButtons[i].button.sprite,Menu.menuButtons[i].button.scaledRect,VectorZero,0,WHITE);
    }
    // DRAWING ARROW
    DrawTextureRec(Menu.atlas,Menu.arrowSprite.sprite,Menu.arrowSprite.pos,WHITE);
}

void update_main_menu(mainMenu* Menu)
{
    for(int i = 0; i < Menu->maxButtons; i++)
    {
        check_button(&Menu->arrowSprite,&Menu->menuButtons[i]);
    }
}

