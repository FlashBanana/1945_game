#define CLOVE_SUITE_NAME BulletsSuite
#include "clove-unit.h"
#include "Bullet.h"

static BulletPool create_test_bullet_pool(int maxBullets)
{
    sprite spr = {0};
    spr.sprite = (Rectangle){ 0.0f, 0.0f, 8.0f, 16.0f };
    spr.scale = 1.0f;

    Texture2D dummyAtlas = {0};
    Vector2 startPos = { 0.0f, 0.0f };
    Vector2 defaultDir = { 0.0f, -1.0f };

    return instantiate_bullet_pool(maxBullets, 4.0, 10.0f, startPos, dummyAtlas, spr, defaultDir, NULL, 0);
}

CLOVE_TEST(instantiate_bullet_pool_initializes_inactive_bullets)
{
    BulletPool pool = create_test_bullet_pool(5);

    CLOVE_INT_EQ(5, pool.maxBullets);
    CLOVE_INT_EQ(0, pool.activeBullets);
    CLOVE_IS_TRUE(pool.bullets != NULL);

    for (int i = 0; i < pool.maxBullets; i++)
    {
        CLOVE_INT_EQ(0, pool.bullets[i].active);
        CLOVE_FLOAT_EQ(10.0f, pool.bullets[i].damage);
    }

    free_bullet_pool(&pool);
}

CLOVE_TEST(spawn_bullet_activates_slot_and_sets_direction)
{
    BulletPool pool = create_test_bullet_pool(4);
    Vector2 pos = { 100.0f, 200.0f };
    Vector2 dir = { 0.5f, -3.0f };

    spawn_bullet(&pool, pos, dir);

    CLOVE_INT_EQ(1, pool.bullets[0].active);
    CLOVE_INT_EQ(0, pool.bullets[1].active);
    CLOVE_FLOAT_EQ(96.0f, pool.bullets[0].position.x);
    CLOVE_FLOAT_EQ(200.0f, pool.bullets[0].position.y);
    CLOVE_FLOAT_EQ(0.5f, pool.bullets[0].direction.x);
    CLOVE_FLOAT_EQ(-3.0f, pool.bullets[0].direction.y);

    free_bullet_pool(&pool);
}
CLOVE_TEST(spawn_bullet_null_pool_is_safe)
{
    spawn_bullet(NULL, (Vector2){ 10.0f, 10.0f }, (Vector2){ 0.0f, -1.0f });
    CLOVE_IS_TRUE(1);
}

CLOVE_TEST(free_bullet_pool_resets_fields)
{
    BulletPool pool = create_test_bullet_pool(3);
    spawn_bullet(&pool, (Vector2){ 50.0f, 50.0f }, (Vector2){ 0.0f, -1.0f });

    free_bullet_pool(&pool);

    CLOVE_IS_TRUE(pool.bullets == NULL);
    CLOVE_IS_TRUE(pool.bulletSounds == NULL);
    CLOVE_INT_EQ(0, pool.maxBullets);
}