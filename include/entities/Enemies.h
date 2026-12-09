#ifndef ENEMIES_H
#define ENEMIES_H

#include "stdlib.h"
#include "Bullet.h"
#include "Perks.h"
#include "constants.h"
#include "engine/Utility.h"
#include "engine/spriteRenderer.h"

typedef struct
{
    int active;
    int health;
    int goesDiagonal;
    int isDying;
    int score;
    float shotSpeed;
    float speed;
    float shootTimer;
    float explosionAnimTimer; // time for each frame of animation
    float OGexplosionAnimTimer;
    int currExplosionFrame;
    Vector2 direction;
    Vector2 pos;
    Texture2D atlas;
    sprite enemy_sprite;
}base_enemy;

typedef struct
{
    int enemySpeed;
    int enemyHealth;
    int enemyScore;
    int maxEnemies;
    Vector2 playerWidth;
    Vector2 playerPos;
    sprite* enemies_sprite;
    base_enemy* enemies;
    perkPool availablePerks;
    BulletPool bulletPool;
}EnemyPool;

/// @brief Initialize enemy
/// @return 
EnemyPool initialize_enemy(int startingHealth, int startingSpeed, int score, int maxEnemies, Texture2D atlas,int enemy_sprites_count, sprite enemies_sprites[],Vector2 playerWidth, BulletPool enemyBullets,perkPool availablePerks);

/// @brief draw enemy
/// @param enemy 
void draw_enemy(EnemyPool* enemy);

void update_enemy(EnemyPool* enemy, Vector2 playerPos, float deltaTime);

void IsEnemyInScreen(base_enemy* enemy, EnemyPool enemyPool);

void SetDirection(EnemyPool* enemyPool, base_enemy* enemy);

void enemyGetDamage(base_enemy* enemy, float damage, perkPool* perksToSpawn);

void deathAnimation(sprite planeExplosion, float deltatime);

void shoot_enemy_bullet(base_enemy* enemy, BulletPool enemyBulletPool);

void increase_enemy_stats(EnemyPool* enemyPool);

#endif