#include "UI/characterSelection.h"

characterSelectionMenu initialize_character_menu(Texture2D atlas, Rectangle characterMenuSize,Rectangle characterMenuTex,button_UI buttons[],int maxButtons)
{
    characterSelectionMenu characterSelectionMenu = {
        .characterMenuSize = characterMenuSize,
        .characterMenuButtons = (button_UI*)malloc(sizeof(maxButtons) * sizeof(button_UI)),
        .characterMenuTex = characterMenuTex,
        .maxButtons = maxButtons,
        .atlas = atlas
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = getScaledRect(buttons[i].button.sprite,0);
        updateScaledSpritePos(&buttons[i].button,buttons[i].button.pos);
        characterSelectionMenu.characterMenuButtons[i] = buttons[i];
    }
    return characterSelectionMenu;
}

void draw_character_selection(characterSelectionMenu Menu)
{
    // DRAWING BUTTONS
    for(int i = 0; i < Menu.maxButtons; i++)
    {
        if(i == 0)
        {
            Vector2 charPos = {75,(GetScreenHeight() - Menu.characterMenuButtons[i].button.scaledRect.height) / 2};
            Menu.characterMenuButtons[i].button.scaledRect.x = charPos.x;
            Menu.characterMenuButtons[i].button.scaledRect.y = charPos.y;
        }
        else
        {
            Vector2 charPos = {
                Menu.characterMenuButtons[i-1].button.scaledRect.x + Menu.characterMenuButtons[i].button.scaledRect.width + 200,
                (GetScreenHeight() - Menu.characterMenuButtons[i].button.scaledRect.height) / 2
            };
            Menu.characterMenuButtons[i].button.scaledRect.x = charPos.x;
            Menu.characterMenuButtons[i].button.scaledRect.y = charPos.y;
        }
        
        DrawTexturePro(Menu.atlas,
                        Menu.characterMenuButtons[i].button.sprite,
                        Menu.characterMenuButtons[i].button.scaledRect,
                        VectorZero,0,WHITE);
    }
}

void update_character_selection(characterSelectionMenu* Menu, sprite* arrowSprite)
{
    for(int i = 0; i < Menu->maxButtons; i++)
        {
            checkButton(arrowSprite,&Menu->characterMenuButtons[i]);
        }
}