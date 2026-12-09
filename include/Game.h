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
#include "VFX.h"

typedef struct
{
    
    player Player;
    EnemyPool enemyPool;
    UI userInterface;
    MapPool map;
    perkPool perks;
    Texture2D atlas;
}Game;



void initializeGame(Game* game,Texture2D atlas);


#endif