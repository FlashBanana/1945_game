#include "UI/gameOver.h"

gameOver initialize_game_over(Texture2D atlas, sprite gameOverSprite,button_UI buttons[], int maxButtons,sprite arrowSprite)
{
    gameOver gameOver = {
        .gameOverSprite = gameOverSprite,
        .gameOverButtons = (button_UI*)malloc(sizeof(maxButtons) * sizeof(button_UI)),
        .maxButtons = maxButtons,
        .atlas = atlas,
        .arrowSprite = arrowSprite
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = getScaledRect(buttons[i].button.sprite,buttons[i].button.scale);
        gameOver.gameOverButtons[i] = buttons[i];
    }
    return gameOver;
}

void draw_game_over(gameOver gameOverSCN)
{
    // DRAWING BACKGROUND
    DrawTextureRec(atlasTXT,gameOverSCN.gameOverSprite.sprite,gameOverSCN.gameOverSprite.pos,WHITE);

    // DRAWING BUTTONS
    for(int i = 0; i < gameOverSCN.maxButtons; i++)
    {
        DrawTextureRec(gameOverSCN.atlas,gameOverSCN.gameOverButtons[i].button.sprite,gameOverSCN.gameOverButtons[i].button.pos,WHITE);
    }
    DrawTextureRec(gameOverSCN.atlas,gameOverSCN.arrowSprite.sprite,gameOverSCN.arrowSprite.pos,WHITE);
}

void update_game_over(gameOver* gameOverSCN)
{
    for(int i = 0; i < gameOverSCN->maxButtons; i++)
    {
        checkButton(&gameOverSCN->arrowSprite,&gameOverSCN->gameOverButtons[i]);
    }
}