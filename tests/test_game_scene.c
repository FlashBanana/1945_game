#define CLOVE_SUITE_NAME GameSceneSuite
#include "clove-unit.h"
#include "UI/gameScene.h"

static gameScene create_test_game_scene(int lives, int health)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyAtlas = {0};
    Rectangle borderRect = { 0.0f, 0.0f, 800.0f, 60.0f };
    Rectangle innerRect = { 2.0f, 2.0f, 796.0f, 56.0f };
    sprite healthBorder = {0};
    Rectangle healthInner = { 10.0f, 10.0f, 300.0f, 23.0f };
    sprite bannerIcon = {0};
    sprite lifeSpr = {0};
    sprite bombSpr = {0};
    bombSpr.sprite = (Rectangle){ 0.0f, 0.0f, 20.0f, 20.0f };
    bombSpr.scale = 1.0f;

    sprite scoreSpr = {0};
    scoreSpr.sprite = (Rectangle){ 0.0f, 0.0f, 64.0f, 24.0f };
    scoreSpr.scale = 1.0f;

    sprite diffSpr = {0};
    diffSpr.sprite = (Rectangle){ 0.0f, 0.0f, 64.0f, 24.0f };
    diffSpr.scale = 1.0f;

    animation diffAnim = {0};
    diffAnim.maxFrames = 3;
    diffAnim.currentFrame = 0;
    diffAnim.OGframeTime = 0.2f;
    diffAnim.frameTime = 0.2f;
    diffAnim.frame.sprite = (Rectangle){ 0.0f, 0.0f, 64.0f, 24.0f };
    diffAnim.invertAnimation = 0;

    return initialize_game_scene(
        dummyAtlas, borderRect, innerRect, healthBorder, healthInner,
        bannerIcon, lifeSpr, bombSpr, scoreSpr, diffSpr, diffAnim, lives, health
    );
}

CLOVE_TEST(initialize_game_scene_sets_health_lives_and_scaled_rects)
{
    gameScene scn = create_test_game_scene(3, 100);

    CLOVE_INT_EQ(3, scn.numLives);
    CLOVE_INT_EQ(100, scn.health);
    CLOVE_FLOAT_EQ(64.0f, scn.scoreSprite.scaledRect.width);
    CLOVE_FLOAT_EQ(24.0f, scn.scoreSprite.scaledRect.height);
    CLOVE_FLOAT_EQ(20.0f, scn.bombSprite.scaledRect.width);
}

CLOVE_TEST(update_game_scene_updates_health_value)
{
    gameScene scn = create_test_game_scene(3, 100);

    update_game_scene(&scn, 45.0f);

    CLOVE_INT_EQ(45, scn.health);
}

CLOVE_TEST(animate_difficulty_advances_frame_when_timer_expires)
{
    deltaTime = 0.25f;
    gameScene scn = create_test_game_scene(3, 100);

    animate_difficulty(&scn);

    CLOVE_INT_EQ(1, scn.difficultyAnim.currentFrame);
    CLOVE_FLOAT_EQ(24.0f, scn.difficultySprite.sprite.y);
}