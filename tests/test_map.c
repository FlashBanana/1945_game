#define CLOVE_SUITE_NAME MapSuite
#include "clove-unit.h"
#include "Map.h"
#include <stdlib.h>

CLOVE_TEST(initialize_map_sets_dimensions_and_water_tiles)
{
    srand(1);
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyTex = {0};
    Rectangle sprites[2] = {
        { 0.0f, 0.0f, 32.0f, 32.0f },
        { 0.0f, 32.0f, 64.0f, 64.0f }
    };

    MapPool map = initialize_map(128, 128, dummyTex, sprites, 1, (Vector2){ 0.0f, 0.0f });

    CLOVE_INT_EQ(5, map.bgWidth);        // (128 / 32) + 1
    CLOVE_INT_EQ(7, map.bgHeight);       // (128 / 32) + 3
    CLOVE_INT_EQ(3, map.islandMapWidth); // (128 / 64) + 1
    CLOVE_INT_EQ(4, map.islandMapHeight);// (128 / 64) + 2
    CLOVE_IS_TRUE(map.tile != NULL);
    CLOVE_IS_TRUE(map.islandTile != NULL);
    CLOVE_INT_EQ(1, map.tile[0].active);

    free_map(&map);
}

CLOVE_TEST(update_map_scrolls_active_water_tiles_downward)
{
    srand(1);
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyTex = {0};
    Rectangle sprites[2] = {
        { 0.0f, 0.0f, 32.0f, 32.0f },
        { 0.0f, 32.0f, 64.0f, 64.0f }
    };

    MapPool map = initialize_map(128, 128, dummyTex, sprites, 1, (Vector2){ 0.0f, -20.0f });
    float initialY = map.tile[0].position.y;

    update_map(&map);

    CLOVE_FLOAT_EQ(initialY + 1.0f, map.tile[0].position.y);

    free_map(&map);
}

CLOVE_TEST(free_map_resets_pointers_and_null_is_safe)
{
    free_map(NULL);

    srand(1);
    screenScale = (Vector2){ 1.0f, 1.0f };
    Texture2D dummyTex = {0};
    Rectangle sprites[2] = {
        { 0.0f, 0.0f, 32.0f, 32.0f },
        { 0.0f, 32.0f, 64.0f, 64.0f }
    };

    MapPool map = initialize_map(128, 128, dummyTex, sprites, 1, (Vector2){ 0.0f, 0.0f });
    free_map(&map);

    CLOVE_IS_TRUE(map.tile == NULL);
    CLOVE_IS_TRUE(map.islandTile == NULL);
    CLOVE_IS_TRUE(map.islandSprites == NULL);
    CLOVE_INT_EQ(0, map.bgWidth);
    CLOVE_INT_EQ(0, map.bgHeight);
}