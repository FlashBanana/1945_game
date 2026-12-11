#include "Map.h"
MapPool initialize_map(int width, int height, Texture2D sprite, Rectangle sprites_positions[],int islandSpritesCount, Vector2 position)
{
    int water_tileW = (int)sprites_positions[0].width;
    int water_tileH = (int)sprites_positions[0].height;
    MapPool map = {
        .bgWidth = (water_tileW > 0) ? (width / water_tileW) + 1 : 0,
        .bgHeight = (water_tileH > 0) ? (height / water_tileH) + 3 : 0,
        .islandMapWidth = (sprites_positions[1].width > 0) ? (width / sprites_positions[1].width) + 1 : 0,
        .islandMapHeight = (sprites_positions[1].height > 0) ? (height / sprites_positions[1].height) + 2 : 0,
        .tile = (MapTile*)malloc(map.bgWidth * map.bgHeight * sizeof(MapTile)),
        .islandTile = (MapTile*)malloc(map.islandMapWidth * map.islandMapHeight * sizeof(MapTile)),
        .islandSprites = (islandSpritesCount > 0)
            ? (Rectangle*)malloc(islandSpritesCount * sizeof(Rectangle))
            : NULL ,
        .islandCounts = islandSpritesCount
    };
    if (map.tile == NULL) {
    map.bgWidth = 0;
    map.bgHeight = 0;
    return map;
    }
    // DEACTIVATING ALL MAP WATER TILES
    for(int i = 0; i < map.bgWidth; i++)
    {
        for(int j = 0; j < map.bgHeight; j++)
        {
            map.tile[j * map.bgWidth + i].sprite = sprite;
            map.tile[j * map.bgWidth + i].spriteSize = sprites_positions[0];
             Vector2 pos = {
                position.x + sprites_positions[0].width * i,
                position.y + sprites_positions[0].height * j
             };
            map.tile[j * map.bgWidth + i].position = pos;
            map.tile[j * map.bgWidth + i].active = 1;
        }
    }
    for (int k = 0; k < map.islandCounts; k++)
    {
        map.islandSprites[k] = sprites_positions[k + 1];
    }
    if(map.islandTile == NULL)
    {
        map.islandMapWidth = 0;
        map.islandMapHeight = 0;
        return map;
    }
    for(int i = 0; i < map.islandMapWidth; i++)
    {
        for(int j = 0; j < map.islandMapHeight; j++)
        {
            map.islandTile[j * map.islandMapWidth + i].sprite = sprite;

            map.islandTile[j * map.islandMapWidth + i].spriteSize = map.islandSprites[rand() % islandSpritesCount];
            Vector2 pos = {
                position.x + sprites_positions[1].width * i,
                position.y + sprites_positions[1].height * j
             };
            map.islandTile[j * map.islandMapWidth + i].position = pos;
            map.islandTile[j * map.islandMapWidth + i].active = rand() % 75 == 74 ? 1 : 0;
        }
    }
    return map;
}

void draw_map(MapPool* map)
{
    // --- DRAWING WATER TILES --- //
    for(int i = 0; i < map->bgWidth; i++)
    {
        for(int j = 0; j < map->bgHeight; j++)
        {
            if(map->tile[j * map->bgWidth + i].active == 1)
            {
                DrawTextureRec(map->tile[j * map->bgWidth + i].sprite,map->tile[j * map->bgWidth + i].spriteSize,map->tile[j * map->bgWidth + i].position,WHITE);
            }
        }
    }
    // --- DRAWING WATER TILES --- //

    // --- DRAWING ISLAND TILES --- //

    for(int i = 0; i < map->islandMapWidth; i++)
    {
        for(int j = 0; j < map->islandMapHeight; j++)
        {
            if(map->islandTile[j * map->islandMapWidth + i].active == 1)
            {
                DrawTextureRec(map->islandTile[j * map->islandMapWidth + i].sprite, map->islandTile[j * map->islandMapWidth + i].spriteSize,map->islandTile[j * map->islandMapWidth + i].position, WHITE);
            }
        }
    }
    // --- DRAWING ISLAND TILES --- //
}

void update_map(MapPool* map)
{
    // --- HANDLING WATER TILES --- //
    for(int i = 0; i < map->bgWidth; i++)
    {
        for(int j = 0; j < map->bgHeight; j++)
        {
            if(map->tile[j * map->bgWidth + i].active == 1)
            {
                map->tile[j * map->bgWidth + i].position.y += 1;
                //IF TILE NOT IN SCREEN BRING IT UP
                if(map->tile[j * map->bgWidth + i].position.y >= GetScreenHeight())
                {
                    map->tile[j * map->bgWidth + i].position.y = -((map->tile[j * map->bgWidth + i].spriteSize.height - 1));
                }
            }
        }
    }
    // --- HANDLING WATER TILES --- //

    // --- HANDLING ISLAND TILES --- //
    for(int i = 0; i < map->islandMapWidth; i++)
    {
        for(int j = 0; j < map->islandMapHeight; j++)
        {
            map->islandTile[j * map->islandMapWidth + i].position.y += 1;
                //IF TILE NOT IN SCREEN BRING IT UP
            if(map->islandTile[j * map->islandMapWidth + i].position.y >= GetScreenHeight() + 64)
            {
                map->islandTile[j * map->islandMapWidth + i].position.y = -((map->islandTile[j * map->islandMapWidth + i].spriteSize.height - 1));
                    
                int rand_idx = (map->islandCounts > 0) ? (rand() % map->islandCounts) : 0;
                map->islandTile[j * map->islandMapWidth + i].spriteSize = map->islandSprites[rand_idx];
                map->islandTile[j * map->islandMapWidth + i].active = rand() % 75 == 74 ? 1 : 0;
            }
        }
    }
    // --- HANDLING ISLAND TILES --- //
}

void free_map(MapPool* map)
{
    if (map == NULL) return;
    free(map->islandSprites);
    free(map->islandTile);
    free(map->tile);
    *map = (MapPool){0};
}