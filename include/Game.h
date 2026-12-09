#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "constants.h"
#include "Bullet.h"
#include "Player.h"
#include "Enemies.h"
#include "Map.h"
#include "UI.h"
#include <stdlib.h>
#include "time.h"
#include "Perks.h"

typedef struct
{
    
    player Player;
    EnemyPool enemyPool;
    UI userInterface;
    MapPool map;
    perkPool perks;
    Texture2D atlas;
}Game;

explosionSprite* initialize_explosions(sprite proj_explosions[],int projCount,sprite planeExplosion, int planeExplAnimFrames);

void initializeGame(Game* game,Texture2D atlas);


#endif