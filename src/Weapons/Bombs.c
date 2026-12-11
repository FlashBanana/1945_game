#include "Bombs.h"

BombPool instantiate_bomb_pool(int maxBombs, double bomb_speed, float damage, Vector2 position, Texture2D atlas, sprite sprite_size, Vector2 direction, Sound bombSound)
{
    BombPool bombPool = {0};
    bombPool.maxBombs = (maxBombs > 0) ? maxBombs : 0;
    bombPool.bomb = (Bomb*)malloc(sizeof(Bomb) * maxBombs);
    bombPool.availableBombs = (maxBombs > 0) ? maxBombs : 0;
    bombPool.bombSound = bombSound;
    sprite_size.scaledRect = get_scaled_rect(sprite_size.sprite, 1);

    for(int i = 0; i < maxBombs; i++)
    {
        Bomb bomb = 
        {
            .active = 0,
            .bomb_speed = bomb_speed,
            .damage = damage,
            .position = position,
            .atlas = atlas,
            .sprite_size = sprite_size,
            .direction = direction,
        };
        bombPool.bomb[i] = bomb;
    }
    return bombPool;
}

void spawn_bomb(BombPool* pool, Vector2 pos, Vector2 direction, int isPlayer)
{
    if(pool == 0) return;

    for(int i = 0; i < pool->availableBombs; i++)
    {
        if(pool->bomb[i].active == 0)
        {
            Vector2 bomb_pos = {0,0};
            bomb_pos.x = pos.x - pool->bomb[i].sprite_size.scaledRect.width/2;
            bomb_pos.y = pos.y;
            pool->bomb[i].position = bomb_pos;
            pool->bomb[i].direction = direction;
            pool->bomb[i].active = 1;
            if(isPlayer == 1) numBombs--;
            update_scaled_sprite_pos(&pool->bomb[i].sprite_size,pool->bomb[i].position);
            return;
        }
    }
}

int is_bomb_in_screen(Bomb bomb)
{
    if(bomb.position.x <= -50.0f || bomb.position.y <= - 25.0f)
    {
        return 0;   
    }
    if(bomb.position.x >= GetScreenWidth() + 50 || bomb.position.y >= GetScreenHeight() - 50)
    {
        return 0;
    }
    return 1;
}

void draw_bomb(BombPool* pool)
{
    for(int i = 0; i < pool->availableBombs; i++)
    {
         if(pool->bomb[i].active == 1)
        {
            update_scaled_sprite_pos(&pool->bomb[i].sprite_size,pool->bomb[i].position);
            //DrawTextureRec(pool->bullets[i].sprite,pool->bullets[i].sprite_size,pool->bullets[i].position,WHITE);
            DrawTexturePro(pool->bomb[i].atlas,pool->bomb[i].sprite_size.sprite,pool->bomb[i].sprite_size.scaledRect,VectorZero,0,WHITE);
        }
    }
}
void update_bomb(BombPool* pool)
{
    for(int i = 0; i < pool->availableBombs; i++)
    {
        if(pool->bomb[i].active == 1)
        {
            pool->bomb[i].position.x += pool->bomb[i].direction.x * pool->bomb[i].bomb_speed;
            pool->bomb[i].position.y += pool->bomb[i].direction.y * pool->bomb[i].bomb_speed;
            if(is_bomb_in_screen(pool->bomb[i]) == 0) 
            {
                pool->bomb[i].active = 0;
            }
            update_scaled_sprite_pos(&pool->bomb[i].sprite_size,pool->bomb[i].position);
        }
    }
}

void free_bomb_pool(BombPool* pool)
{
    free(pool->bomb);
    pool->bomb = NULL;
    pool->maxBombs = 0;
    pool->availableBombs = 0;
}

