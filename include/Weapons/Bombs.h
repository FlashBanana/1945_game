#ifndef BOMBS_H
#define BOMBS_H

#include "stdlib.h"
#include "globals.h"
#include "engine/spriteRenderer.h"

typedef struct
{
    double bomb_speed;
    float damage;
    Vector2 position;
    Texture2D atlas;
    sprite sprite_size;
    Vector2 direction;
    int active; //1 -> active | 0 -> inactive
}Bomb;

typedef struct
{
    Bomb* bomb;
    Sound bombSound;
    int maxBombs;
    int availableBombs;
}BombPool;

BombPool instantiate_bomb_pool(int maxBullets, double bullet_speed, float damage, Vector2 position, Texture2D atlas, sprite sprite_size, Vector2 direction, Sound bombSound);
void draw_bomb(BombPool* bullet);
void update_bomb(BombPool* bullet);
void spawn_bomb(BombPool* pool, Vector2 pos, Vector2 direction, int isPlayer);
int is_bomb_in_screen(Bomb bomb);
void free_bomb_pool(BombPool* pool);
#endif