#include "spriteRenderer.h"

Texture2D atlasTXT = {0};

Rectangle getScaledRect(Rectangle sprite_size, float scale)
{
    if(scale < 0.0f) scale = 1.0f;
    Rectangle spriteScaled = {
        sprite_size.x,
        sprite_size.y,
        (sprite_size.width * scale) * screenScale.x,
        (sprite_size.height * scale) * screenScale.y
    };

    return spriteScaled;
} // rect for mainly collisions calculations

void updateScaledSpritePos(sprite* spireToUpdate,Vector2 pos)
{
    spireToUpdate->pos = pos;
        spireToUpdate->scaledRect = (Rectangle){
            spireToUpdate->pos.x,
            spireToUpdate->pos.y,
            (spireToUpdate->sprite.width * spireToUpdate->scale) * screenScale.x,
            (spireToUpdate->sprite.height * spireToUpdate->scale) * screenScale.y
        };
}