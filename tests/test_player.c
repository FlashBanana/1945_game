#define CLOVE_SUITE_NAME PlayerSuite
#include "clove-unit.h"
#include "Player.h"

static Player create_test_player(int lives, int numBullets, int maxBulletsInPool)
{
    Info stats = {0};
    stats.position = (Vector2){ 100.0f, 300.0f };
    stats.speed = 5.0f;
    stats.health = 100.0f;
    stats.maxHealth = 100.0f;
    stats.spriteInfo.sprite = (Rectangle){ 0.0f, 0.0f, 32.0f, 32.0f };
    stats.spriteInfo.scale = 1.0f;

    sprite bulletSpr = {0};
    bulletSpr.sprite = (Rectangle){ 0.0f, 0.0f, 8.0f, 16.0f };
    bulletSpr.scale = 1.0f;
    Texture2D dummyAtlas = {0};
    stats.bulletPool = instantiate_bullet_pool(
        maxBulletsInPool, 4.0, 10.0f, (Vector2){ 0.0f, 0.0f }, dummyAtlas, bulletSpr, (Vector2){ 0.0f, -1.0f }, NULL, 0
    );

    Timer flicker = {0};
    Sound dummySound = {0};
    Player p = initialize_player(lives, stats, flicker, dummySound, dummySound);
    p.numBullets = numBullets;
    return p;
}

CLOVE_TEST(get_turret_position_returns_top_center_of_sprite)
{
    Player p = create_test_player(3, 1, 4);
    Vector2 turret = get_turret_position(&p);

    CLOVE_FLOAT_EQ(116.0f, turret.x); // 100 + 32/2
    CLOVE_FLOAT_EQ(300.0f, turret.y);

    free_bullet_pool(&p.playerStats.bulletPool);
}

CLOVE_TEST(get_damage_reduces_health_without_losing_life)
{
    lives = 3;
    Player p = create_test_player(3, 1, 4);

    get_damage(&p, 40.0f);

    CLOVE_FLOAT_EQ(60.0f, p.playerStats.health);
    CLOVE_INT_EQ(3, lives);
    CLOVE_INT_EQ(0, p.isInvulnerable);

    free_bullet_pool(&p.playerStats.bulletPool);
}

CLOVE_TEST(get_damage_lethal_decrements_lives_and_sets_invulnerability)
{
    lives = 3;
    Player p = create_test_player(3, 1, 4);

    get_damage(&p, 100.0f);

    CLOVE_INT_EQ(2, lives);
    CLOVE_FLOAT_EQ(100.0f, p.playerStats.health);
    CLOVE_INT_EQ(1, p.isInvulnerable);

    free_bullet_pool(&p.playerStats.bulletPool);
}

CLOVE_TEST(check_num_bullets_spawns_three_spread_bullets)
{
    Player p = create_test_player(3, 3, 6);

    check_num_bullets(p);

    CLOVE_INT_EQ(1, p.playerStats.bulletPool.bullets[0].active);
    CLOVE_INT_EQ(1, p.playerStats.bulletPool.bullets[1].active);
    CLOVE_INT_EQ(1, p.playerStats.bulletPool.bullets[2].active);
    CLOVE_INT_EQ(0, p.playerStats.bulletPool.bullets[3].active);

    CLOVE_FLOAT_EQ(-0.5f, p.playerStats.bulletPool.bullets[0].direction.x);
    CLOVE_FLOAT_EQ(0.0f, p.playerStats.bulletPool.bullets[1].direction.x);
    CLOVE_FLOAT_EQ(0.5f, p.playerStats.bulletPool.bullets[2].direction.x);
    CLOVE_FLOAT_EQ(-3.0f, p.playerStats.bulletPool.bullets[1].direction.y);

    free_bullet_pool(&p.playerStats.bulletPool);
}