#include "spriteRenderer.h"

Texture2D atlasTXT = {0};

Rectangle get_scaled_rect(Rectangle sprite_size, float scale)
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

void update_scaled_sprite_pos(sprite* spireToUpdate,Vector2 pos)
{
    spireToUpdate->pos = pos;
        spireToUpdate->scaledRect = (Rectangle){
            spireToUpdate->pos.x,
            spireToUpdate->pos.y,
            (spireToUpdate->sprite.width * spireToUpdate->scale) * screenScale.x,
            (spireToUpdate->sprite.height * spireToUpdate->scale) * screenScale.y
        };
}

Vector2 get_sprite_center(sprite Sprite)
{
    return (Vector2){Sprite.scaledRect.width/2,Sprite.scaledRect.height/2};
}