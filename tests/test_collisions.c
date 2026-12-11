#define CLOVE_SUITE_NAME CollisionsSuite
#include "clove-unit.h"
#include "Collisions.h"

Rectangle get_boss_collision(Boss* boss);

CLOVE_TEST(get_enemy_and_player_collision_match_position_and_scaled_size)
{
    BaseEnemy enemy = {0};
    enemy.enemyInfo.position = (Vector2){ 50.0f, 80.0f };
    enemy.enemyInfo.spriteInfo.scaledRect = (Rectangle){ 50.0f, 80.0f, 24.0f, 24.0f };

    Rectangle enemyRect = get_enemy_collision(&enemy);
    CLOVE_FLOAT_EQ(50.0f, enemyRect.x);
    CLOVE_FLOAT_EQ(80.0f, enemyRect.y);
    CLOVE_FLOAT_EQ(24.0f, enemyRect.width);
    CLOVE_FLOAT_EQ(24.0f, enemyRect.height);

    Player p = {0};
    p.playerStats.position = (Vector2){ 120.0f, 300.0f };
    p.playerStats.spriteInfo.scaledRect = (Rectangle){ 120.0f, 300.0f, 32.0f, 32.0f };

    Rectangle playerRect = get_player_collision(&p);
    CLOVE_FLOAT_EQ(120.0f, playerRect.x);
    CLOVE_FLOAT_EQ(300.0f, playerRect.y);
    CLOVE_FLOAT_EQ(32.0f, playerRect.width);
    CLOVE_FLOAT_EQ(32.0f, playerRect.height);
}

CLOVE_TEST(get_boss_collision_centers_rect_around_scaledRect)
{
    Boss boss = {0};
    boss.bossInfo.spriteInfo.scaledRect = (Rectangle){ 200.0f, 150.0f, 80.0f, 60.0f };

    Rectangle bossRect = get_boss_collision(&boss);
    CLOVE_FLOAT_EQ(160.0f, bossRect.x); // 200 - 80/2
    CLOVE_FLOAT_EQ(120.0f, bossRect.y); // 150 - 60/2
    CLOVE_FLOAT_EQ(80.0f, bossRect.width);
    CLOVE_FLOAT_EQ(60.0f, bossRect.height);
}

CLOVE_TEST(get_bullet_bomb_and_perk_collision_match_bounds)
{
    Bullet b = {0};
    b.position = (Vector2){ 10.0f, 20.0f };
    b.sprite_size.scaledRect = (Rectangle){ 10.0f, 20.0f, 8.0f, 16.0f };

    Rectangle bRect = get_bullet_collision(&b);
    CLOVE_FLOAT_EQ(10.0f, bRect.x);
    CLOVE_FLOAT_EQ(20.0f, bRect.y);
    CLOVE_FLOAT_EQ(8.0f, bRect.width);
    CLOVE_FLOAT_EQ(16.0f, bRect.height);

    Bomb bomb = {0};
    bomb.position = (Vector2){ 30.0f, 40.0f };
    bomb.sprite_size.scaledRect = (Rectangle){ 30.0f, 40.0f, 16.0f, 16.0f };

    Rectangle bombRect = get_bomb_collision(&bomb);
    CLOVE_FLOAT_EQ(30.0f, bombRect.x);
    CLOVE_FLOAT_EQ(40.0f, bombRect.y);
    CLOVE_FLOAT_EQ(16.0f, bombRect.width);
    CLOVE_FLOAT_EQ(16.0f, bombRect.height);

    perk pk = {0};
    pk.pos = (Vector2){ 70.0f, 90.0f };
    pk.perkSprite.scaledRect = (Rectangle){ 70.0f, 90.0f, 18.0f, 18.0f };

    Rectangle pkRect = get_perk_collision(&pk);
    CLOVE_FLOAT_EQ(70.0f, pkRect.x);
    CLOVE_FLOAT_EQ(90.0f, pkRect.y);
    CLOVE_FLOAT_EQ(18.0f, pkRect.width);
    CLOVE_FLOAT_EQ(18.0f, pkRect.height);
}