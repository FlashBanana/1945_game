#ifndef BULLET_H
#define BULLET_H

#include "stdlib.h"
#include "constants.h"
#include "engine/spriteRenderer.h"

typedef struct
{
    double bullet_speed;
    float damage;
    Vector2 position;
    Texture2D atlas;
    sprite sprite_size;
    Vector2 direction;
    int active; //1 -> active | 0 -> inactive
}Bullet;

typedef struct
{
    Bullet* bullets;
    Sound* bulletSounds;
    int maxBulletSounds;
    int maxBullets;
    int activeBullets;
}BulletPool;

BulletPool instantiate_bullet_pool(int maxBullets, double bullet_speed, float damage, Vector2 position, Texture2D atlas, sprite sprite_size, Vector2 direction,Sound bulletSounds[], int maxBulletSounds);
void draw_bullet(BulletPool* bullet);
void update_bullet(BulletPool* bullet);
void spawn_bullet(BulletPool* pool, Vector2 pos, Vector2 direction);
int IsInScreen(Bullet bullet);

#endif