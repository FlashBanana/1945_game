#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include "globals.h"
#include "Weapons/Bullet.h"
#include "entities/Player.h"
#include "entities/Enemies.h"
#include "base_boss.h"
#include "Map.h"
#include "UI/UI.h"
#include <stdlib.h>
#include "time.h"
#include "Perks.h"
#include "VFX.h"

extern Timer bossSpawnTimer;

typedef struct
{   
    Player Player;
    EnemyPool enemyPool;
    UI userInterface;
    MapPool map;
    PerkPool perks;
    Texture2D atlas;
    Boss boss;
}Game;



void initialize_game(Game* game,Texture2D atlas);

void free_game(Game* game);

void restart_game(button_UI* button);

void close_game(button_UI* button);

#endif