#include "UI/gameOver.h"

gameOver initialize_game_over(Texture2D atlas, sprite gameOverSprite, sprite scoreSprite,button_UI buttons[], int maxButtons,sprite arrowSprite)
{
    scoreSprite.scaledRect = get_scaled_rect(scoreSprite.sprite, scoreSprite.scale);
    update_scaled_sprite_pos(&scoreSprite,scoreSprite.pos);

    gameOver gameOver = {
        .gameOverSprite = gameOverSprite,
        .gameOverButtons = (button_UI*)malloc(sizeof(maxButtons) * sizeof(button_UI)),
        .maxButtons = maxButtons,
        .atlas = atlas,
        .arrowSprite = arrowSprite,
        .scoreSprite = scoreSprite
    };

    for(int i = 0; i < maxButtons; i++)
    {
        buttons[i].button.scaledRect = get_scaled_rect(buttons[i].button.sprite,buttons[i].button.scale);
        update_scaled_sprite_pos(&buttons[i].button,buttons[i].button.pos);
        gameOver.gameOverButtons[i] = buttons[i];
    }
    return gameOver;
}

void draw_game_over(gameOver gameOverSCN)
{
    DrawText("!! GAME OVER !!", screenWidth / 3, 20, 36, YELLOW);
    // DRAWING BUTTONS
    for(int i = 0; i < gameOverSCN.maxButtons; i++)
    {
        DrawTexturePro(gameOverSCN.atlas,gameOverSCN.gameOverButtons[i].button.sprite,gameOverSCN.gameOverButtons[i].button.scaledRect,VectorZero,0,WHITE);
    }
    DrawTexturePro(gameOverSCN.atlas,gameOverSCN.scoreSprite.sprite,gameOverSCN.scoreSprite.scaledRect,VectorZero,0,WHITE);
    DrawText(TextFormat("%i",(int)score),gameOverSCN.scoreSprite.pos.x + gameOverSCN.scoreSprite.scaledRect.width + 15, gameOverSCN.scoreSprite.pos.y + 1, 30, YELLOW);
    // DRAWING ARROW
    DrawTextureRec(gameOverSCN.atlas,gameOverSCN.arrowSprite.sprite,gameOverSCN.arrowSprite.pos,WHITE);
}

void update_game_over(gameOver* gameOverSCN)
{
    for(int i = 0; i < gameOverSCN->maxButtons; i++)
    {
        check_button(&gameOverSCN->arrowSprite,&gameOverSCN->gameOverButtons[i]);
    }
}