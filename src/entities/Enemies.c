#include "Enemies.h"

void draw_enemy(EnemyPool* enemyPool)
{
    for(int i = 0; i < enemyPool->maxEnemies; i++)
    {
        if(enemyPool->enemies[i].active == 1)
        {
            DrawTexturePro(enemyPool->enemies[i].atlas,enemyPool->enemies[i].enemy_sprite.sprite,enemyPool->enemies[i].enemy_sprite.scaledRect,VectorZero,0,WHITE);
        }
    } 
}

void update_enemy(EnemyPool* enemyPool,Vector2 playerPos,float deltaTime)
{
    enemyPool->playerPos = playerPos;
    for(int i = 0; i < enemyPool->maxEnemies; i++)
   {
        if(enemyPool->enemies[i].isDying == 1)
        {
            Vector2 explosionPos = 
            {
                enemyPool->enemies[i].pos.x - ((explosionSprites->planeExplosion->sprite.width - enemyPool->enemies[i].enemy_sprite.scaledRect.width) / 2),
                enemyPool->enemies[i].pos.y - ((explosionSprites->planeExplosion->sprite.height - enemyPool->enemies[i].enemy_sprite.scaledRect.height) / 2)
            };
            Rectangle explosionAnimFrame = {(explosionSprites->planeExplosion->sprite.x + (explosionSprites->planeExplosion->sprite.width + 16) * enemyPool->enemies[i].currExplosionFrame),
                                            explosionSprites->planeExplosion->sprite.y,
                                            explosionSprites->planeExplosion->sprite.width,
                                            explosionSprites->planeExplosion->sprite.height
                                            };
            DrawTextureRec(enemyPool->enemies[i].atlas,explosionAnimFrame,explosionPos,WHITE);
            enemyPool->enemies[i].explosionAnimTimer -= deltaTime;
            if(enemyPool->enemies[i].explosionAnimTimer < 0.0f)
            {
                enemyPool->enemies[i].currExplosionFrame++;
                enemyPool->enemies[i].explosionAnimTimer = enemyPool->enemies[i].OGexplosionAnimTimer;
            }
            if(enemyPool->enemies[i].currExplosionFrame >= explosionSprites->planeExplAnimFrames)
            {
                enemyPool->enemies[i].isDying = 0;
                enemyPool->enemies[i].currExplosionFrame = 0;
            }
        }
        else
        {
            enemyPool->enemies[i].pos.y += enemyPool->enemies[i].direction.y * enemyPool->enemySpeed;
            enemyPool->enemies[i].pos.x += enemyPool->enemies[i].direction.x * enemyPool->enemySpeed;
            updateScaledSpritePos(&enemyPool->enemies[i].enemy_sprite,enemyPool->enemies[i].pos);

            // --- RESETTING THE ENEMY WHEN OUT OF BOUNDS --- //
            IsEnemyInScreen(&enemyPool->enemies[i],*enemyPool);
            // --- RESETTING THE ENEMY WHEN OUT OF BOUNDS --- //

            // --- SHOOTING LOGIC --- //
            shoot_enemy_bullet(&enemyPool->enemies[i],enemyPool->bulletPool);
            // --- SHOOTING LOGIC --- //
        } 
    } 
}

EnemyPool initialize_enemy(int startingHealth, int startingSpeed, int score, int maxEnemies, Texture2D atlas,int enemy_sprites_count, sprite enemies_sprites[],Vector2 playerWidth, BulletPool enemyBullets, perkPool availablePerks)
{

    EnemyPool enemyPool = {0};   
    Vector2 pos = {0,0};
    enemyPool.enemies = (maxEnemies > 0) ? (base_enemy*)malloc((size_t)maxEnemies * sizeof(base_enemy)) : NULL;

    // INITIALIZING POOL VARIABLES
    Vector2 startingPlayerPos = {0,0};
    enemyPool.playerPos = startingPlayerPos;
    enemyPool.enemyHealth = startingHealth;
    enemyPool.enemySpeed = startingSpeed;
    enemyPool.playerWidth = playerWidth;
    enemyPool.bulletPool = enemyBullets;
    enemyPool.maxEnemies = maxEnemies;
    enemyPool.enemies_sprite = (sprite*)malloc(enemy_sprites_count * sizeof(sprite));
    enemyPool.availablePerks = availablePerks;
    enemyPool.enemyScore = score;
    // SETTING ENEMY SPRITES IN POOL
    for(int i = 0; i < enemy_sprites_count; i++)
    {
        enemyPool.enemies_sprite[i] = enemies_sprites[i];
    }
    
    // INITIALIZING ENEMIES IN THE POOL
    pos.y = -32;
    Vector2 startingDirection = {0,1};
    for(int i = 0; i < maxEnemies; i++)
    {
        // INITIALIZING FIRST ONE AS ACTIVE
        enemyPool.enemies[i].active = (i == 0) ? 1 : 0;
        enemyPool.enemies[i].atlas = atlas;
        // SETTING ENEMY POSITION
        float randomPos = rand() % GetScreenWidth();
        pos.x = randomPos > GetScreenWidth() - enemies_sprites[0].scaledRect.width ? randomPos - enemies_sprites[0].scaledRect.width : randomPos;
        enemyPool.enemies[i].pos = pos;
        enemyPool.enemies[i].enemy_sprite = enemies_sprites[rand() % enemy_sprites_count];
        enemyPool.enemies[i].shotSpeed = 60;
        enemyPool.enemies[i].score = score;
        enemyPool.enemies[i].shootTimer = enemyPool.enemies[i].shotSpeed;
        enemyPool.enemies[i].goesDiagonal = rand() % 2;
        enemyPool.enemies[i].direction = startingDirection;
        enemyPool.enemies[i].health = enemyPool.enemyHealth;
        enemyPool.enemies[i].speed = enemyPool.enemySpeed;
        enemyPool.enemies[i].explosionAnimTimer = 0.1f;
        enemyPool.enemies[i].OGexplosionAnimTimer = 0.1f;
        enemyPool.enemies[i].isDying = 0;
        enemyPool.enemies[i].currExplosionFrame = 0;
        enemyPool.enemies[i].enemy_sprite.scaledRect = getScaledRect(enemies_sprites[0].sprite,enemies_sprites[0].scale);
    };
    return enemyPool;
}

void IsEnemyInScreen(base_enemy* enemy, EnemyPool pool)
{
    if((enemy->pos.x >= GetScreenWidth() + enemy->enemy_sprite.scaledRect.width || enemy->pos.x <= -enemy->enemy_sprite.scaledRect.width) || enemy->pos.y >= GetScreenHeight() + enemy->enemy_sprite.scaledRect.width)
    {
        Vector2 pos = {0,0};
        enemy->shootTimer = enemy->shotSpeed;
        enemy->health = pool.enemyHealth;
        enemy->speed = pool.enemySpeed;
        enemy->score = pool.enemyScore;
        float randomPos = (float)(rand() % GetScreenWidth());
        pos.x = randomPos > GetScreenWidth() - enemy->enemy_sprite.scaledRect.width ? randomPos - enemy->enemy_sprite.scaledRect.width : randomPos;
        pos.y = - enemy->enemy_sprite.scaledRect.height;
        enemy->pos = pos;
        enemy->active = decimal_random(0,1) < 0.25f ? 1 : 0;
        SetDirection(&pool,enemy);
        updateScaledSpritePos(&enemy->enemy_sprite,enemy->pos);
    }
}

void SetDirection(EnemyPool* pool, base_enemy* enemy)
{
    if (pool == NULL || enemy == NULL) return;

    float enemyCenterX = enemy->pos.x + (enemy->enemy_sprite.scaledRect.width * 0.5f);
    float playerCenterX = pool->playerPos.x + (pool->playerWidth.x * 0.5f);
    float diffX = playerCenterX - enemyCenterX;

    float deadzone = 150.0f; // tolleranza in pixel prima di virare
    float w = enemy->enemy_sprite.sprite.width;
    float h = enemy->enemy_sprite.sprite.height;
    float y = enemy->enemy_sprite.sprite.y;

    Vector2 direction = { .x = 0.0f, .y = 1.0f };

    if (diffX > deadzone)
    {
        // Il player è a destra del nemico -> vai verso destra (+1)
        direction.x = 1.0f;
        enemy->enemy_sprite.sprite = (Rectangle){ 37.0f, y, w, h };
    }
    else if (diffX < -deadzone)
    {
        // Il player è a sinistra del nemico -> vai verso sinistra (-1)
        direction.x = -1.0f;
        enemy->enemy_sprite.sprite = (Rectangle){ 235.0f, y, w, h };
    }
    else
    {
        // Allineato entro la deadzone -> vai dritto (0)
        direction.x = 0.0f;
        enemy->enemy_sprite.sprite = (Rectangle){ 4.0f, y, w, h };
    }

    enemy->direction = direction;
}

void enemyGetDamage(base_enemy* enemy, float damage, perkPool* perksToSpawn)
{
    enemy->health -= damage;
    if(enemy->health <= 0)
    {
        enemy->active = 0;
        enemy->isDying = 1;
        score += enemy->score;
        spawnPerk(perksToSpawn, enemy->pos);
        enemy->pos.y += rand() % 64;
    }
}

void shoot_enemy_bullet(base_enemy* enemy, BulletPool enemyBulletPool)
{
    if(enemy->active == 1)
    {
        enemy->shootTimer -= 1;
        if(enemy->shootTimer <= 0)
        {
            Vector2 bulletSpeed = {0, enemy->direction.y * 3};
            Vector2 bulletOrigin = {enemy->pos.x + (enemy->enemy_sprite.scaledRect.width / 2),enemy->pos.y + enemy->enemy_sprite.scaledRect.height};
            spawn_bullet(&enemyBulletPool,bulletOrigin,bulletSpeed);
            enemy->shootTimer = enemy->shotSpeed;
        }
    }
}

void increase_enemy_stats(EnemyPool* enemyPool)
{
    enemyPool->enemyHealth *= 1 + (0.15f * difficultyLevel);
    enemyPool->enemySpeed *= 1 + (0.05f * difficultyLevel);
    enemyPool->enemyScore *= 1 + (0.15f * difficultyLevel);
}