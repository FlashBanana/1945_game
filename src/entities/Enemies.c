#include "Enemies.h"

void draw_enemy(EnemyPool* enemyPool)
{
    for(int i = 0; i < enemyPool->maxEnemies; i++)
    {
        if(enemyPool->enemies[i].active == 1)
        {
            DrawTexturePro(enemyPool->enemies[i].enemyInfo.atlas,enemyPool->enemies[i].enemyInfo.spriteInfo.sprite,enemyPool->enemies[i].enemyInfo.spriteInfo.scaledRect,VectorZero,0,WHITE);
            update_scaled_sprite_pos(&enemyPool->enemies[i].enemyInfo.spriteInfo,enemyPool->enemies[i].enemyInfo.position);
        }
    } 
}

void update_enemy(EnemyPool* enemyPool,Vector2 playerPos,float deltaTime)
{
    enemyPool->playerPos = playerPos;
    for(int i = 0; i < enemyPool->maxEnemies; i++)
   {
        Rectangle rect = enemyPool->enemies[i].enemyInfo.spriteInfo.scaledRect;
        if (enemyPool->enemies[i].isDying == 1)
        {
            if(enemyPool->enemies[i].currExplosionFrame == 0) PlaySound(planeExplosionSFX);
            if(playPlaneExplosion(enemyPool->enemyPoolInfo.atlas, enemyPool->enemies[i].enemyInfo.position,(Vector2){ rect.width, rect.height },&enemyPool->enemies[i].currExplosionFrame, &enemyPool->enemies[i].explosionTimer, deltaTime))
            enemyPool->enemies[i].isDying = 0;
        }
        else
        {
            enemyPool->enemies[i].enemyInfo.position.y += enemyPool->enemies[i].direction.y * enemyPool->enemyPoolInfo.speed;
            enemyPool->enemies[i].enemyInfo.position.x += enemyPool->enemies[i].direction.x * enemyPool->enemyPoolInfo.speed;
            update_scaled_sprite_pos(&enemyPool->enemies[i].enemyInfo.spriteInfo,enemyPool->enemies[i].enemyInfo.position);

            is_enemy_in_screen(&enemyPool->enemies[i], *enemyPool);
            shoot_enemy_bullet(&enemyPool->enemies[i], &enemyPool->enemyPoolInfo.bulletPool, deltaTime);
            // --- SHOOTING LOGIC --- //
        } 
    } 
}

void spawn_enemy(EnemyPool* pool, BaseEnemy* enemy, int active)
{

    enemy->enemyInfo = pool->enemyPoolInfo;
    enemy->enemyInfo.spriteInfo = enemy->enemyInfo.multiSpriteInfo[rand() % enemy->enemyInfo.maxSprites];
    enemy->enemyInfo.spriteInfo.scaledRect = get_scaled_rect(enemy->enemyInfo.spriteInfo.sprite, enemy->enemyInfo.spriteInfo.scale);
    enemy->enemyInfo.position.x = rand() % (screenWidth - (int)enemy->enemyInfo.spriteInfo.scaledRect.width);
    enemy->enemyInfo.position.y = -enemy->enemyInfo.spriteInfo.scaledRect.height ;

    enemy->active = active;
    enemy->isDying = 0;
    enemy->currExplosionFrame = 0;
    enemy->score = pool->enemyScore;
    enemy->direction = (Vector2){ 0, 1 };
    enemy->explosionTimer = pool->explosionTimer;
    enemy->enemyInfo.health = pool->enemyPoolInfo.health;
    enemy->enemyInfo.speed = pool->enemyPoolInfo.speed;
    enemy->enemyInfo.shotTimer = pool->enemyPoolInfo.shotTimer;
    enemy->enemyInfo.shotTimer.timerCheck = enemy->enemyInfo.shotTimer.timerDuration;

    set_direction(pool, enemy);
    update_scaled_sprite_pos(&enemy->enemyInfo.spriteInfo, enemy->enemyInfo.position);
}

EnemyPool initialize_enemy(Info enemyPoolInfo,Timer explosionTimer,sprite enemySprites[], float spawnChance, int score, int maxEnemies,int enemy_sprites_count,Vector2 playerWidth, PerkPool availablePerks)
{

    EnemyPool enemyPool = {0};   
    enemyPool.enemies = (maxEnemies > 0) ? (BaseEnemy*)malloc((size_t)maxEnemies * sizeof(BaseEnemy)) : NULL;
    enemyPool.enemyPoolInfo = enemyPoolInfo;
    enemyPool.enemyScore = score;
    enemyPool.playerPos = VectorZero;
    enemyPool.playerWidth = playerWidth;
    enemyPool.maxEnemies = maxEnemies;
    enemyPool.enemyPoolInfo.multiSpriteInfo = malloc(enemy_sprites_count * sizeof(sprite));
    enemyPool.availablePerks = availablePerks;
    enemyPool.spawnChance = spawnChance;
    enemyPool.explosionTimer = explosionTimer;
    
    for(int i = 0; i < enemyPoolInfo.maxSprites; i++)
    {
        enemyPool.enemyPoolInfo.multiSpriteInfo[i] = enemySprites[i];
    }
    for(int i = 0; i < maxEnemies; i++)
    {
        spawn_enemy(&enemyPool,&enemyPool.enemies[i],i == 0 ? 1 : 0);
    };
    return enemyPool;
}

void is_enemy_in_screen(BaseEnemy* enemy, EnemyPool pool)
{
    if((enemy->enemyInfo.position.x >= GetScreenWidth() + enemy->enemyInfo.spriteInfo.scaledRect.width || enemy->enemyInfo.position.x <= -enemy->enemyInfo.spriteInfo.scaledRect.width) || enemy->enemyInfo.position.y >= GetScreenHeight() + enemy->enemyInfo.spriteInfo.scaledRect.width)
    {
        spawn_enemy(&pool,enemy,decimal_random(0,1) < pool.spawnChance ? 1 : 0);
    }
}

void set_direction(EnemyPool* pool, BaseEnemy* enemy)
{
    if (pool == NULL || enemy == NULL) return;

    float enemyCenterX = enemy->enemyInfo.position.x + (enemy->enemyInfo.spriteInfo.scaledRect.width * 0.5f);
    float playerCenterX = pool->playerPos.x + (pool->playerWidth.x * 0.5f);
    float diffX = playerCenterX - enemyCenterX;

    float deadzone = 150.0f; 
    float w = enemy->enemyInfo.spriteInfo.sprite.width;
    float h = enemy->enemyInfo.spriteInfo.sprite.height;
    float y = enemy->enemyInfo.spriteInfo.sprite.y;

    Vector2 direction = { .x = 0.0f, .y = 1.0f };

    if (diffX > deadzone)
    {
        direction.x = 1.0f;
        enemy->enemyInfo.spriteInfo.sprite = (Rectangle){ 37.0f, y, w, h };
    }
    else if (diffX < -deadzone)
    {
        direction.x = -1.0f;
        enemy->enemyInfo.spriteInfo.sprite = (Rectangle){ 235.0f, y, w, h };
    }
    else
    {
        direction.x = 0.0f;
        enemy->enemyInfo.spriteInfo.sprite = (Rectangle){ 4.0f, y, w, h };
    }

    enemy->direction = direction;
}

void enemy_get_damage(BaseEnemy* enemy, float damage, PerkPool* perksToSpawn)
{
    enemy->enemyInfo.health -= damage;
    if(enemy->enemyInfo.health <= 0)
    {
        enemy->active = 0;
        enemy->isDying = 1;
        score += enemy->score;
        spawn_perk(perksToSpawn, enemy->enemyInfo.position);
        enemy->enemyInfo.position.y += rand() % 64;
    }
}

void shoot_enemy_bullet(BaseEnemy* enemy, BulletPool* bulletPool, float deltaTime)
{
    if (enemy->active != 1) return;

    enemy->enemyInfo.shotTimer.timerCheck -= deltaTime;
    if (enemy->enemyInfo.shotTimer.timerCheck <= 0)
    {
        Vector2 bulletSpeed = { 0, enemy->direction.y * 3 };
        Vector2 bulletOrigin =
        {
            enemy->enemyInfo.position.x + enemy->enemyInfo.spriteInfo.scaledRect.width / 2,
            enemy->enemyInfo.position.y + enemy->enemyInfo.spriteInfo.scaledRect.height
        };
        spawn_bullet(bulletPool, bulletOrigin, bulletSpeed);
        enemy->enemyInfo.shotTimer.timerCheck = enemy->enemyInfo.shotTimer.timerDuration;
    }
}

void increase_enemy_stats(EnemyPool* enemyPool)
{
    enemyPool->enemyPoolInfo.health *= 1 + (0.15f * difficultyLevel);
    enemyPool->enemyPoolInfo.speed *= 1 + (0.05f * difficultyLevel);
    clamp_float(&enemyPool->enemyPoolInfo.speed,0,5);
    enemyPool->enemyScore *= 1 + (0.15f * difficultyLevel);
}

void free_enemy_pool(EnemyPool* pool)
{
    if (pool == NULL) return;
    free_bullet_pool(&pool->enemyPoolInfo.bulletPool);
    free_bomb_pool(&pool->enemyPoolInfo.bombPool);
    free(pool->enemyPoolInfo.multiSpriteInfo);
    free(pool->enemies);
    *pool = (EnemyPool){0};
}