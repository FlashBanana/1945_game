#define CLOVE_SUITE_NAME BombsSuite
#include "clove-unit.h"
#include "Bombs.h"

static BombPool create_test_bomb_pool(int maxBombs)
{
    sprite spr = {0};
    spr.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };
    spr.scale = 1.0f;

    Texture2D dummyAtlas = {0};
    Sound dummySound = {0};
    Vector2 startPos = { 0.0f, 0.0f };
    Vector2 defaultDir = { 0.0f, 1.0f };

    return instantiate_bomb_pool(maxBombs, 3.0, 25.0f, startPos, dummyAtlas, spr, defaultDir, dummySound);
}

CLOVE_TEST(instantiate_bomb_pool_sets_capacity_and_inactive_slots)
{
    BombPool pool = create_test_bomb_pool(4);

    CLOVE_INT_EQ(4, pool.maxBombs);
    CLOVE_INT_EQ(4, pool.availableBombs);
    CLOVE_IS_TRUE(pool.bomb != NULL);

    for (int i = 0; i < pool.maxBombs; i++)
    {
        CLOVE_INT_EQ(0, pool.bomb[i].active);
        CLOVE_FLOAT_EQ(25.0f, pool.bomb[i].damage);
    }

    free_bomb_pool(&pool);
}

CLOVE_TEST(spawn_bomb_activates_slot_sets_pos_and_decrements_numBombs)
{
    numBombs = 3;
    BombPool pool = create_test_bomb_pool(3);
    Vector2 pos = { 120.0f, 90.0f };
    Vector2 dir = { 0.0f, 1.0f };

    spawn_bomb(&pool, pos, dir, 1);

    CLOVE_INT_EQ(1, pool.bomb[0].active);
    CLOVE_INT_EQ(0, pool.bomb[1].active);
    CLOVE_FLOAT_EQ(112.0f, pool.bomb[0].position.x); // 120 - 16/2
    CLOVE_FLOAT_EQ(90.0f, pool.bomb[0].position.y);
    CLOVE_INT_EQ(2, numBombs);

    free_bomb_pool(&pool);
}

CLOVE_TEST(spawn_bomb_null_pool_is_safe)
{
    numBombs = 2;
    spawn_bomb(NULL, (Vector2){ 10.0f, 10.0f }, (Vector2){ 0.0f, 1.0f }, 1);
    CLOVE_INT_EQ(2, numBombs);
}

CLOVE_TEST(free_bomb_pool_resets_pointers_and_counts)
{
    BombPool pool = create_test_bomb_pool(2);
    free_bomb_pool(&pool);

    CLOVE_IS_TRUE(pool.bomb == NULL);
    CLOVE_INT_EQ(0, pool.maxBombs);
    CLOVE_INT_EQ(0, pool.availableBombs);
}