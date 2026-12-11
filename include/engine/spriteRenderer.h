#ifndef SPRITERENDERER_H
#define SPRITERENDERER_H

#include "raylib.h"
#include "globals.h"
#include <stdlib.h>

typedef struct
{
    Vector2 pos;
    Rectangle sprite;
    Rectangle scaledRect; 
    float scale;
}sprite;

static int is_texture_available(Rectangle textureRect)
{
    return textureRect.x == 0.0f && textureRect.y == 0.0f && textureRect.width == 0.0f && textureRect.height == 0.0f;
}

Rectangle get_scaled_rect(Rectangle sprite_size, float scale);

void update_scaled_sprite_pos(sprite* spriteToUpdate,Vector2 pos);

Vector2 get_sprite_center(sprite Sprite);

#endif