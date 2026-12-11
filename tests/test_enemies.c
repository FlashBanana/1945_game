#define CLOVE_SUITE_NAME EnemiesSuite
#include "clove-unit.h"
#include "Enemies.h"
#include <stdlib.h>

static EnemyPool create_test_enemy_pool(int maxEnemies, int spriteCount)
{
    Info poolInfo = {0};
    poolInfo.health = 50.0f;
    poolInfo.speed = 2.0f;
    poolInfo.maxSprites = spriteCount;
    poolInfo.shotTimer.timerDuration = 1.5f;
    poolInfo.shotTimer.timerCheck = 1.5f;

    sprite* sprites = (sprite*)calloc((size_t)spriteCount, sizeof(sprite));
    for (int i = 0; i < spriteCount; i++)
    {
        sprites[i].sprite = (Rectangle){ 4.0f, 0.0f, 24.0f, 24.0f };
        sprites[i].scale = 1.0f;
    }

    Timer expTimer = {0};
    PerkPool dummyPerks = {0};
    Vector2 playerWidth = { 32.0f, 32.0f };

    EnemyPool pool = initialize_enemy(poolInfo, expTimer, sprites, 0.0f, 100, maxEnemies, spriteCount, playerWidth, dummyPerks);
    free(sprites);
    return pool;
}

static void cleanup_test_enemy_pool(EnemyPool* pool)
{
    free(pool->enemyPoolInfo.multiSpriteInfo);
    free(pool->enemies);
    *pool = (EnemyPool){0};
}

CLOVE_TEST(initialize_enemy_sets_first_active_and_rest_inactive)
{
    screenWidth = 800;
    EnemyPool pool = create_test_enemy_pool(3, 1);

    CLOVE_INT_EQ(3, pool.maxEnemies);
    CLOVE_IS_TRUE(pool.enemies != NULL);
    CLOVE_INT_EQ(1, pool.enemies[0].active);
    CLOVE_INT_EQ(0, pool.enemies[1].active);
    CLOVE_INT_EQ(0, pool.enemies[2].active);

    cleanup_test_enemy_pool(&pool);
}

CLOVE_TEST(set_direction_tracks_player_right_left_and_deadzone)
{
    EnemyPool pool = create_test_enemy_pool(1, 1);
    BaseEnemy enemy = {0};
    enemy.enemyInfo.position = (Vector2){ 200.0f, 50.0f };
    enemy.enemyInfo.spriteInfo.sprite = (Rectangle){ 4.0f, 0.0f, 24.0f, 24.0f };
    enemy.enemyInfo.spriteInfo.scaledRect = (Rectangle){ 200.0f, 50.0f, 24.0f, 24.0f };

    pool.playerPos = (Vector2){ 400.0f, 300.0f }; // diffX > 150
    set_direction(&pool, &enemy);
    CLOVE_FLOAT_EQ(1.0f, enemy.direction.x);
    CLOVE_FLOAT_EQ(1.0f, enemy.direction.y);

    pool.playerPos = (Vector2){ 0.0f, 300.0f }; // diffX < -150
    set_direction(&pool, &enemy);
    CLOVE_FLOAT_EQ(-1.0f, enemy.direction.x);

    pool.playerPos = (Vector2){ 200.0f, 300.0f }; // dentro deadzone
    set_direction(&pool, &enemy);
    CLOVE_FLOAT_EQ(0.0f, enemy.direction.x);

    cleanup_test_enemy_pool(&pool);
}

CLOVE_TEST(enemy_get_damage_reduces_health_and_defeats_when_zero)
{
    score = 50;
    EnemyPool pool = create_test_enemy_pool(1, 1);
    BaseEnemy enemy = {0};
    enemy.active = 1;
    enemy.isDying = 0;
    enemy.score = 120;
    enemy.enemyInfo.health = 40.0f;
    enemy.enemyInfo.position = (Vector2){ 100.0f, 100.0f };

    enemy_get_damage(&enemy, 15.0f, &pool.availablePerks);
    CLOVE_FLOAT_EQ(25.0f, enemy.enemyInfo.health);
    CLOVE_INT_EQ(1, enemy.active);
    CLOVE_INT_EQ(50, score);

    enemy_get_damage(&enemy, 25.0f, &pool.availablePerks);
    CLOVE_INT_EQ(0, enemy.active);
    CLOVE_INT_EQ(1, enemy.isDying);
    CLOVE_INT_EQ(170, score);

    cleanup_test_enemy_pool(&pool);
}

CLOVE_TEST(increase_enemy_stats_scales_health_speed_and_score)
{
    difficultyLevel = 2;
    EnemyPool pool = create_test_enemy_pool(1, 1);
    pool.enemyPoolInfo.health = 100.0f;
    pool.enemyPoolInfo.speed = 3.0f;
    pool.enemyScore = 100;

    increase_enemy_stats(&pool);

    CLOVE_FLOAT_EQ(130.0f, pool.enemyPoolInfo.health);
    CLOVE_FLOAT_EQ(3.3f, pool.enemyPoolInfo.speed);
    CLOVE_INT_EQ(130, pool.enemyScore);

    cleanup_test_enemy_pool(&pool);
}