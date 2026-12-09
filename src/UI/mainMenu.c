#include "UI/mainMenu.h"

mainMenu initialize_main_menu(Texture2D atlas, Rectangle menuSize,Rectangle menuTex,button_UI buttons[],int maxButtons, sprite arrowSprite)
{
    mainMenu mainMenu = {
        .menuSize = menuSize,
        .menuButtons = (button_UI*)malloc(maxButtons * sizeof(button_UI)),
        .menuTex = menuTex,
        .maxButtons = maxButtons,
        .atlas = atlas,
        .arrowSprite = arrowSprite
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = getScaledRect(buttons[i].button.sprite,0);
        updateScaledSpritePos(&buttons[i].button,buttons[i].button.pos);
        mainMenu.menuButtons[i] = buttons[i];
    }
    return mainMenu;
}

void draw_main_menu(mainMenu Menu)
{
    //TraceLog(LOG_INFO,"ce %d", atlasTXT);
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
        checkButton(&Menu->arrowSprite,&Menu->menuButtons[i]);
    }
}

