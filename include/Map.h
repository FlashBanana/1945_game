#ifndef MAP_H
#define MAP_H

#include "engine/spriteRenderer.h"
#include "stdlib.h"

typedef struct
{
    Texture2D sprite;
    Rectangle sprite_size;
    Vector2 position;
    int active;
}MapTile;

typedef struct
{
    int bg_width;
    int bg_height;
    int island_map_width;
    int island_map_height;
    int island_counts;
    MapTile* tile;
    MapTile* islandTile;
    Rectangle* island_sprites;
}MapPool;

MapPool initialize_map(int width, int height, Texture2D sprite, Rectangle sprites_positions[],int island_sprites_count,Vector2 position);
void draw_map(MapPool* map);
void update_map(MapPool* map);
#endif