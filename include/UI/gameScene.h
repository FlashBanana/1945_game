#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "UI/buttons.h"
#include "constants.h"
#include "engine/spriteRenderer.h"
#include "engine/VFX.h"

typedef struct
{
    Rectangle borderRect;
    Rectangle innerRect;
    sprite healthBarBorder;
    Rectangle healthBarInner;
    sprite difficultySprite;
    animation difficultyAnim;
    sprite scoreSprite;
    sprite bombSprite;
    sprite bannerIconSprite;
    sprite livesSprite;
    Texture2D atlas;
    int numLives;
    int health;
}gameScene;

gameScene initialize_game_scene(Texture2D atlas, Rectangle borderRect,Rectangle innerRect, sprite borderHealthBar, Rectangle innerHealthBar, sprite bannerIconSprite, sprite lifeSprite, sprite bombSprite, sprite scoreSprite,sprite difficultySprite,animation difficultyAnimation, int numLives, int health);

void draw_game_scene(gameScene gameSCN);

void update_game_scene(gameScene* gameSCN, float health);

void animate_difficulty(gameScene* gameSCN);

#endif