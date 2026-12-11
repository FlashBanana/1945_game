#ifndef GAMEOVER_H
#define GAMEOVER_H

#include "engine/spriteRenderer.h"
#include "UI/buttons.h"
#include "globals.h"

typedef struct
{
    sprite gameOverSprite;
    sprite arrowSprite;
    sprite scoreSprite;
    button_UI* gameOverButtons;
    Texture2D atlas;
    int maxButtons;
}gameOver;

gameOver initialize_game_over(Texture2D atlas, sprite gameOverSprite, sprite scoreSprite,button_UI buttons[], int maxButtons,sprite arrowSprite);

void draw_game_over(gameOver gameOverSCN);

void update_game_over(gameOver* gameOverSCN);

#endif