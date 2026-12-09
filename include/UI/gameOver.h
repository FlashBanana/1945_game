#ifndef GAMEOVER_H
#define GAMEOVER_H

#include "engine/spriteRenderer.h"
#include "UI/buttons.h"
#include "constants.h"

typedef struct
{
    sprite gameOverSprite;
    sprite arrowSprite;
    button_UI* gameOverButtons;
    Texture2D atlas;
    int maxButtons;
}gameOver;

gameOver initialize_game_over(Texture2D atlas, sprite gameOverSprite,button_UI buttons[], int maxButtons,sprite arrowSprite);

void draw_game_over(gameOver gameOverSCN);

void update_game_over(gameOver* gameOverSCN);

#endif