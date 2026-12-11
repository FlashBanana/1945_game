#define CLOVE_SUITE_NAME VFXSuite
#include "clove-unit.h"
#include "engine/VFX.h"

CLOVE_TEST(initialize_explosions_rejects_null_or_non_positive_count)
{
    sprite proj[1] = {0};
    sprite plane = {0};

    CLOVE_IS_TRUE(initialize_explosions(NULL, 1, plane, 4) == NULL);
    CLOVE_IS_TRUE(initialize_explosions(proj, 0, plane, 4) == NULL);
    CLOVE_IS_TRUE(initialize_explosions(proj, -2, plane, 4) == NULL);
}

CLOVE_TEST(initialize_and_free_explosions_copies_sprites_and_sets_counts)
{
    sprite proj[2] = {0};
    proj[0].sprite = (Rectangle){ 0.0f, 0.0f, 16.0f, 16.0f };
    proj[1].sprite = (Rectangle){ 16.0f, 0.0f, 16.0f, 16.0f };

    sprite plane = {0};
    plane.sprite = (Rectangle){ 0.0f, 64.0f, 32.0f, 32.0f };

    explosionSprite* exp = initialize_explosions(proj, 2, plane, 5);

    CLOVE_IS_TRUE(exp != NULL);
    CLOVE_INT_EQ(2, exp->maxSprites);
    CLOVE_INT_EQ(5, exp->planeExplAnimFrames);
    CLOVE_IS_TRUE(exp->projExplosions != NULL);
    CLOVE_IS_TRUE(exp->planeExplosion != NULL);
    CLOVE_FLOAT_EQ(16.0f, exp->projExplosions[1].sprite.x);
    CLOVE_FLOAT_EQ(64.0f, exp->planeExplosion->sprite.y);

    free_explosions(exp);
}

CLOVE_TEST(play_plane_explosion_advances_frame_and_finishes_at_max_frames)
{
    sprite proj[1] = {0};
    sprite plane = {0};
    plane.sprite = (Rectangle){ 0.0f, 64.0f, 32.0f, 32.0f };

    explosionSprite* prevExplosions = explosionSprites;
    explosionSprite* exp = initialize_explosions(proj, 1, plane, 2);
    explosionSprites = exp;

    Texture2D dummyAtlas = {0};
    Vector2 pos = { 100.0f, 100.0f };
    Vector2 targetSize = { 32.0f, 32.0f };
    Timer timer = { .timerDuration = 0.2f, .timerCheck = 0.2f };
    int currFrame = 0;

    int finished = playPlaneExplosion(dummyAtlas, pos, targetSize, &currFrame, &timer, 0.25f);
    CLOVE_INT_EQ(0, finished);
    CLOVE_INT_EQ(1, currFrame);

    finished = playPlaneExplosion(dummyAtlas, pos, targetSize, &currFrame, &timer, 0.25f);
    CLOVE_INT_EQ(1, finished);
    CLOVE_INT_EQ(0, currFrame);
    CLOVE_FLOAT_EQ(0.2f, timer.timerCheck);

    explosionSprites = prevExplosions;
    free_explosions(exp);
}