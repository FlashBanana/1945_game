#define CLOVE_SUITE_NAME SpriteRendererSuite
#include "clove-unit.h"
#include "engine/spriteRenderer.h"

CLOVE_TEST(get_scaled_rect_applies_scale_and_screenScale)
{
    screenScale = (Vector2){ 2.0f, 1.5f };
    Rectangle src = { 10.0f, 20.0f, 16.0f, 8.0f };

    Rectangle scaled = get_scaled_rect(src, 1.25f);

    CLOVE_FLOAT_EQ(10.0f, scaled.x);
    CLOVE_FLOAT_EQ(20.0f, scaled.y);
    CLOVE_FLOAT_EQ(40.0f, scaled.width);  // 16 * 1.25 * 2.0
    CLOVE_FLOAT_EQ(15.0f, scaled.height); // 8 * 1.25 * 1.5
}

CLOVE_TEST(get_scaled_rect_negative_scale_defaults_to_one)
{
    screenScale = (Vector2){ 1.0f, 1.0f };
    Rectangle src = { 0.0f, 0.0f, 20.0f, 10.0f };

    Rectangle scaled = get_scaled_rect(src, -2.0f);

    CLOVE_FLOAT_EQ(20.0f, scaled.width);
    CLOVE_FLOAT_EQ(10.0f, scaled.height);
}

CLOVE_TEST(update_scaled_sprite_pos_updates_pos_and_scaledRect)
{
    screenScale = (Vector2){ 1.0f, 2.0f };
    sprite spr = {0};
    spr.sprite = (Rectangle){ 0.0f, 0.0f, 12.0f, 6.0f };
    spr.scale = 1.0f;

    update_scaled_sprite_pos(&spr, (Vector2){ 45.0f, 80.0f });

    CLOVE_FLOAT_EQ(45.0f, spr.pos.x);
    CLOVE_FLOAT_EQ(80.0f, spr.pos.y);
    CLOVE_FLOAT_EQ(45.0f, spr.scaledRect.x);
    CLOVE_FLOAT_EQ(80.0f, spr.scaledRect.y);
    CLOVE_FLOAT_EQ(12.0f, spr.scaledRect.width);
    CLOVE_FLOAT_EQ(12.0f, spr.scaledRect.height);
}

CLOVE_TEST(get_sprite_center_returns_half_scaled_dimensions)
{
    sprite spr = {0};
    spr.scaledRect = (Rectangle){ 10.0f, 20.0f, 32.0f, 16.0f };

    Vector2 center = get_sprite_center(spr);

    CLOVE_FLOAT_EQ(16.0f, center.x);
    CLOVE_FLOAT_EQ(8.0f, center.y);
}