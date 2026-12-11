#ifndef ENEMIES_H
#define ENEMIES_H

#include "stdlib.h"
#include "Bullet.h"
#include "Perks.h"
#include "globals.h"
#include "engine/Utility.h"
#include "engine/spriteRenderer.h"
#include "entities/EntityStats.h"

typedef struct
{
    int active;
    int isDying;
    int score;
    int currExplosionFrame;
    Timer explosionTimer;
    Vector2 direction;
    sprite enemySprite;
    Info enemyInfo;
}BaseEnemy;

typedef struct
{
    int enemyScore;
    int maxEnemies;
    float spawnChance;
    Vector2 playerWidth;
    Vector2 playerPos;
    BaseEnemy* enemies;
    Timer explosionTimer;
    PerkPool availablePerks;
    Info enemyPoolInfo;
}EnemyPool;

/// @brief Initialize enemy
/// @return 
EnemyPool initialize_enemy(Info enemyPoolInfo,Timer explosionAnimTimer, sprite enemySprites[], float spawnChance, int score, int maxEnemies,int enemy_sprites_count,Vector2 playerWidth, PerkPool availablePerks);
/// @brief draw enemy
/// @param enemy 
void draw_enemy(EnemyPool* enemy);

void update_enemy(EnemyPool* enemy, Vector2 playerPos, float deltaTime);

void is_enemy_in_screen(BaseEnemy* enemy, EnemyPool enemyPool);

void set_direction(EnemyPool* enemyPool, BaseEnemy* enemy);

void enemy_get_damage(BaseEnemy* enemy, float damage, PerkPool* perksToSpawn);

void shoot_enemy_bullet(BaseEnemy* enemy, BulletPool* enemyBulletPool, float deltaTime);

void increase_enemy_stats(EnemyPool* enemyPool);

void spawn_enemy(EnemyPool* pool, BaseEnemy* enemy, int active);

void free_enemy_pool(EnemyPool* pool);

#endif