#define CLOVE_SUITE_NAME PerkSuite
#include "clove-unit.h"
#include "Perks.h"
#include <stdlib.h>

static PerkPool create_test_perk_pool(int maxPerks, int maxOnScreen, double spawnChance)
{
    perk* sprites = (perk*)calloc((size_t)maxPerks, sizeof(perk));
    for (int i = 0; i < maxPerks; i++)
    {
        sprites[i].type = (perkType)(i % 3);
        sprites[i].perkSprite.scale = 1.0f;
        sprites[i].perkSprite.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };
    }

    Texture2D dummyAtlas = {0};
    PerkPool pool = initialize_perk_pool(sprites, maxPerks, maxOnScreen, spawnChance, dummyAtlas);
    free(sprites);
    return pool;
}

static void cleanup_test_perk_pool(PerkPool* pool)
{
    free(pool->perksOnScreen);
    free(pool->availablePerks);
    pool->perksOnScreen = NULL;
    pool->availablePerks = NULL;
}

CLOVE_TEST(initialize_perk_pool_sets_capacity_and_deactivates_available_perks)
{
    PerkPool pool = create_test_perk_pool(3, 4, 1.0);

    CLOVE_INT_EQ(3, pool.maxPerks);
    CLOVE_INT_EQ(4, pool.maxPerksOnScreen);
    CLOVE_IS_TRUE(pool.availablePerks != NULL);
    CLOVE_IS_TRUE(pool.perksOnScreen != NULL);

    for (int i = 0; i < pool.maxPerks; i++)
    {
        CLOVE_INT_EQ(0, pool.availablePerks[i].active);
        CLOVE_FLOAT_EQ(0.0f, pool.availablePerks[i].pos.x);
        CLOVE_FLOAT_EQ(0.0f, pool.availablePerks[i].pos.y);
    }

    cleanup_test_perk_pool(&pool);
}

CLOVE_TEST(spawn_perk_activates_slot_and_sets_position)
{
    srand(1);
    PerkPool pool = create_test_perk_pool(2, 3, 1.0);
    Vector2 spawnPos = { 120.0f, 80.0f };

    spawn_perk(&pool, spawnPos);

    CLOVE_INT_EQ(1, pool.perksOnScreen[0].active);
    CLOVE_FLOAT_EQ(120.0f, pool.perksOnScreen[0].pos.x);
    CLOVE_FLOAT_EQ(80.0f, pool.perksOnScreen[0].pos.y);
    CLOVE_INT_EQ(0, pool.perksOnScreen[1].active);

    cleanup_test_perk_pool(&pool);
}

CLOVE_TEST(update_perk_moves_active_perk_downward)
{
    PerkPool pool = create_test_perk_pool(1, 2, 1.0);
    deltaTime = 0.016f;
    pool.perksOnScreen[0].active = 1;
    pool.perksOnScreen[0].pos = (Vector2){ 50.0f, 40.0f };
    pool.perksOnScreen[0].perkSprite.scale = 1.0f;
    pool.perksOnScreen[0].perkSprite.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };

    update_perk(&pool);

    CLOVE_FLOAT_EQ(41.0f, pool.perksOnScreen[0].pos.y);

    cleanup_test_perk_pool(&pool);
}

CLOVE_TEST(play_perk_animation_advances_frame_when_timer_expires)
{
    deltaTime = 0.25f;
    perk testPerk = {0};
    testPerk.active = 1;
    testPerk.anim.maxFrames = 3;
    testPerk.anim.currentFrame = 0;
    testPerk.anim.OGframeTime = 0.2f;
    testPerk.anim.frameTime = 0.2f;
    testPerk.anim.frame.sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };
    testPerk.anim.invertAnimation = 0;

    play_perk_animation(&testPerk);

    CLOVE_INT_EQ(1, testPerk.anim.currentFrame);
    CLOVE_FLOAT_EQ(16.0f, testPerk.perkSprite.sprite.y);
}