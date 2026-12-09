
#include "Collisions.h"

Rectangle getEnemyCollision(base_enemy* enemy)
{
    Rectangle collisionRect = {
        .height = enemy->enemy_sprite.scaledRect.height,
        .width = enemy->enemy_sprite.scaledRect.width,
        .x = enemy->pos.x,
        .y = enemy->pos.y
    };
    return collisionRect;
}

Rectangle getPlayerCollision(player* Player)
{
    Rectangle collisionRect = {
        .height = Player->sprite_size.scaledRect.height,
        .width = Player->sprite_size.scaledRect.width,
        .x = Player->position.x,
        .y = Player->position.y
    };
    return collisionRect;
}

Rectangle getBulletCollision(Bullet* bullet)
{
    return (Rectangle){
        bullet->position.x,
        bullet->position.y,
        bullet->sprite_size.scaledRect.width,
        bullet->sprite_size.scaledRect.height
    };
}

Rectangle getBombCollision(Bomb* bullet)
{
    return (Rectangle){
        bullet->position.x,
        bullet->position.y,
        bullet->sprite_size.scaledRect.width,
        bullet->sprite_size.scaledRect.height
    };
}

Rectangle getPerkCollision(perk* Perk)
{
    Rectangle collisionRect = {
        Perk->pos.x,
        Perk->pos.y,
        Perk->perkSprite.scaledRect.width,
        Perk->perkSprite.scaledRect.height
    };

    return collisionRect;
}

void update_collisions(player* Player, BulletPool* enemyBulletPool, BulletPool* PlayerBulletPool, EnemyPool* enemyPool, perkPool* perks)
{
    #pragma region ENEMY <=> PLAYER
    if(Player->isInvulnerable == 0)
    {
        #pragma region ENEMIES COLLISION
        for(int i = 0; i < enemyPool->maxEnemies; i++)
        {
            if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;

            if(CheckCollisionRecs(getPlayerCollision(Player),getEnemyCollision(&enemyPool->enemies[i])))
            {
                Rectangle colPoint = GetCollisionRec(getPlayerCollision(Player),getEnemyCollision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                enemyPool->enemies[i].isDying = 1;
                enemyPool->enemies[i].active = 0;
                GetDamage(Player, 5);
            }
        }
        #pragma endregion

        #pragma region ENEMY BULLET => PLAYER
        for(int i = 0; i < enemyBulletPool->maxBullets; i++)
        {
            if(enemyBulletPool->bullets[i].active == 0) continue;

            if(CheckCollisionRecs(getPlayerCollision(Player),getBulletCollision(&enemyBulletPool->bullets[i])))
            {
                Rectangle colPoint = GetCollisionRec(getPlayerCollision(Player),getBulletCollision(&enemyBulletPool->bullets[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                GetDamage(Player,enemyBulletPool->bullets[i].damage);
                enemyBulletPool->bullets[i].active = 0;
                enemyBulletPool->bullets[i].position = VectorZero;
            }
        }
        #pragma endregion

        #pragma region PERK <=> PLAYER
        for(int i = 0; i < perks->maxPerksOnScreen; i++)
        {
            if(perks->perksOnScreen[i].active == 0) continue;

            if(CheckCollisionRecs(getPlayerCollision(Player),getPerkCollision(&perks->perksOnScreen[i])))
            {
                perks->perksOnScreen[i].active = 0;
                switch((int)perks->perksOnScreen[i].type)
                {
                    case 0:
                    lives += 1;
                    clampInt(&lives,0,7);
                    break;
                    case 1:
                    Player->numBullets += 1;
                    clampInt(&Player->numBullets,0,7);
                    break;
                    case 2:
                    Player->playerBombPool.availableBombs += 3;
                    numBombs = Player->playerBombPool.availableBombs;
                    clampInt(&Player->playerBombPool.availableBombs,0,6);
                    break;
                }
                memset(&perks->perksOnScreen[i], 0, sizeof(perks->perksOnScreen[i]));
            }
        }
        #pragma endregion
    }
    #pragma endregion

    #pragma region ENEMY COLLISIONS

    for(int i = 0; i < enemyPool->maxEnemies; i++)
    {
        if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
        for(int j = 0; j < PlayerBulletPool->maxBullets; j++)
        {
            if(PlayerBulletPool->bullets[j].active == 0) continue;
            if(CheckCollisionRecs(getBulletCollision(&PlayerBulletPool->bullets[j]),getEnemyCollision(&enemyPool->enemies[i])))
            {
                if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
                Rectangle colPoint = GetCollisionRec(getBulletCollision(&PlayerBulletPool->bullets[j]),getEnemyCollision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                enemyGetDamage(&enemyPool->enemies[i],PlayerBulletPool->bullets[j].damage,&enemyPool->availablePerks);
                PlayerBulletPool->bullets[j].active = 0;
                PlayerBulletPool->bullets[j].position = VectorZero;
            }
        }
        for(int j = 0; j < Player->playerBombPool.availableBombs; j++)
        {
            if(Player->playerBombPool.bomb[j].active == 0) continue;
            if(CheckCollisionRecs(getBombCollision(&Player->playerBombPool.bomb[j]),getEnemyCollision(&enemyPool->enemies[i])))
            {
                if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
                Rectangle colPoint = GetCollisionRec(getBombCollision(&Player->playerBombPool.bomb[j]),getEnemyCollision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                enemyGetDamage(&enemyPool->enemies[i],Player->playerBombPool.bomb[j].damage,&enemyPool->availablePerks);
                Player->playerBombPool.bomb[j].active = 0;
                Player->playerBombPool.bomb[j].position = VectorZero;
            }
        }
    }
    #pragma endregion

    #pragma region BULLET COLLISIONS | ENEMY BULLET <=> PLAYER BULLET

    for(int i = 0; i < enemyBulletPool->maxBullets; i++)
    {
        if(enemyBulletPool->bullets[i].active == 0) continue;
        for(int j = 0; j < PlayerBulletPool->maxBullets; j++)
        {
            if(PlayerBulletPool->bullets[j].active == 0) continue;
            if(CheckCollisionRecs(getBulletCollision(&PlayerBulletPool->bullets[j]),getBulletCollision(&enemyBulletPool->bullets[i])))
            {
                Rectangle colPoint = GetCollisionRec(getBulletCollision(&PlayerBulletPool->bullets[j]),getBulletCollision(&enemyBulletPool->bullets[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                PlayerBulletPool->bullets[j].active = 0;
                enemyBulletPool->bullets[j].active = 0;
                enemyBulletPool->bullets[i].position = VectorZero;
                PlayerBulletPool->bullets[j].position = VectorZero;
            }
        }
    }

    #pragma endregion
}