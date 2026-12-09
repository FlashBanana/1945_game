#ifndef SPRITERENDERER_H
#define SPRITERENDERER_H

#include "raylib.h"
#include "constants.h"
#include <stdlib.h>

typedef struct
{
    Vector2 pos;
    Rectangle sprite;
    Rectangle scaledRect; 
    float scale;
}sprite;

static int IsTextureAvailable(Rectangle textureRect)
{
    return textureRect.x == 0.0f && textureRect.y == 0.0f && textureRect.width == 0.0f && textureRect.height == 0.0f;
}

Rectangle getScaledRect(Rectangle sprite_size, float scale);

void updateScaledSpritePos(sprite* spriteToUpdate,Vector2 pos);

#endif