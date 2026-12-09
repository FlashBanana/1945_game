#ifndef PLAYER_H
#define PLAYER_H

#include "Bullet.h"
#include "constants.h"
#include "Bombs.h"
#include "engine/spriteRenderer.h"


typedef struct
{
    double speed;
    int lives;
    int isInvulnerable;
    int isFlickering;
    int numBullets;
    float health;
    float maxHealth;
    float invulnerabilityTimer;
    float flickerTimer;
    float shotTimer;
    float OGshotTimer;
    float bombTimer;
    float OGbombTimer;
    Vector2 bulletDirection;
    Vector2 position;
    Texture2D atlas;
    Sound PlaneSound;
    Sound supportPlaneSound;
    sprite sprite_size;
    BulletPool playerBulletPool;
    BombPool playerBombPool;
}player;

player initialize_player(double speed, int lives, float health, float shotSpeed, float bombSpeed, Vector2 position, Texture2D atlas, sprite sprite_size, BulletPool playerBulletPool, BombPool playerBombPool,Vector2 bulletDirection, Sound PlaneSound, Sound supportPlaneSound);

void draw_player(player* player);

void update_player(player* player,float deltaTime);

Vector2 GetTurretPosition(player* player);

void GetDamage(player* Player, float damage);

void check_num_bullets(player Player);

void LoseHealthAnimation(player* Player);

#endif