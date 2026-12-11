#include "Bullet.h"

BulletPool instantiate_bullet_pool(int maxBullets, double bullet_speed, float damage, Vector2 position, Texture2D atlas, sprite sprite_size, Vector2 direction, Sound bulletSounds[], int maxBulletSounds)
{
    BulletPool bulletPool = {0};
    bulletPool.maxBullets = (maxBullets > 0) ? maxBullets : 0;
    bulletPool.bullets = (Bullet*)malloc(sizeof(Bullet) * maxBullets);
    bulletPool.bulletSounds = (Sound*)malloc(maxBulletSounds * sizeof(Sound));
    bulletPool.maxBulletSounds = maxBulletSounds;
    sprite_size.scaledRect = get_scaled_rect(sprite_size.sprite, 1);

    for(int i = 0; i < maxBulletSounds;i++)
    {
        bulletPool.bulletSounds[i] = bulletSounds[i];
    }
    for(int i = 0; i < maxBullets; i++)
    {
        Bullet bullet = 
        {
            .active = 0,
            .bullet_speed = bullet_speed,
            .damage = damage,
            .position = position,
            .atlas = atlas,
            .sprite_size = sprite_size,
            .direction = direction,
        };
        bulletPool.bullets[i] = bullet;
    }
    return bulletPool;
}

void spawn_bullet(BulletPool* pool, Vector2 pos, Vector2 direction)
{
    if(pool == 0) return;

    for(int i = 0; i < pool->maxBullets; i++)
    {
        if(pool->bullets[i].active != 1)
        {
            Vector2 bullet_pos = {0,0};
            bullet_pos.x = pos.x - pool->bullets[i].sprite_size.scaledRect.width/2;
            bullet_pos.y = pos.y;
            pool->bullets[i].position = bullet_pos;
            pool->bullets[i].direction = direction;
            pool->bullets[i].active = 1;
            pool->activeBullets++;
            return;
        }
    }
}

int is_bullet_in_screen(Bullet bullet)
{
    if(bullet.position.x <= -50.0f || bullet.position.y <= - 25.0f)
    {
        return 0;   
    }
    if(bullet.position.x >= GetScreenWidth() + 50 || bullet.position.y >= GetScreenHeight() - 50)
    {
        return 0;
    }
    return 1;
}

void draw_bullet(BulletPool* pool)
{
    for(int i = 0; i < pool->maxBullets; i++)
    {
         if(pool->bullets[i].active == 1)
        {
            update_scaled_sprite_pos(&pool->bullets[i].sprite_size,pool->bullets[i].position);
            //DrawTextureRec(pool->bullets[i].sprite,pool->bullets[i].sprite_size,pool->bullets[i].position,WHITE);
            DrawTexturePro(pool->bullets[i].atlas,pool->bullets[i].sprite_size.sprite,pool->bullets[i].sprite_size.scaledRect,VectorZero,0,WHITE);
        }
    }
}
void update_bullet(BulletPool* pool)
{
    for(int i = 0; i < pool->maxBullets; i++)
    {
        if(pool->bullets[i].active == 1)
        {
            pool->bullets[i].position.x += pool->bullets[i].direction.x * pool->bullets[i].bullet_speed;
            pool->bullets[i].position.y += pool->bullets[i].direction.y * pool->bullets[i].bullet_speed;
            if(is_bullet_in_screen(pool->bullets[i]) == 0) 
            {
                pool->bullets[i].active = 0;
                pool->activeBullets--;
            }
            update_scaled_sprite_pos(&pool->bullets[i].sprite_size,pool->bullets[i].position);
        }
    }
}

void free_bullet_pool(BulletPool* pool)
{
    if (pool == NULL) return;
    free(pool->bullets);
    free(pool->bulletSounds);   // array di handle copiato; i Sound vanno scaricati a parte
    pool->bullets = NULL;
    pool->bulletSounds = NULL;
    pool->maxBullets = 0;
    pool->maxBulletSounds = 0;
    pool->activeBullets = 0;
}