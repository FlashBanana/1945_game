#ifndef MAP_H
#define MAP_H

#include "engine/spriteRenderer.h"
#include "stdlib.h"

typedef struct
{
    Texture2D sprite;
    Rectangle spriteSize;
    Vector2 position;
    int active;
}MapTile;

typedef struct
{
    int bgWidth;
    int bgHeight;
    int islandMapWidth;
    int islandMapHeight;
    int islandCounts;
    MapTile* tile;
    MapTile* islandTile;
    Rectangle* islandSprites;
}MapPool;

MapPool initialize_map(int width, int height, Texture2D sprite, Rectangle spritesPositions[],int islandSpritesCount,Vector2 position);
void draw_map(MapPool* map);
void update_map(MapPool* map);
void free_map(MapPool* map);
#endif