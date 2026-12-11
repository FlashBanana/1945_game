#include "Collisions.h"

Rectangle get_enemy_collision(BaseEnemy* enemy)
{
    Rectangle collisionRect = {
        .height = enemy->enemyInfo.spriteInfo.scaledRect.height,
        .width = enemy->enemyInfo.spriteInfo.scaledRect.width,
        .x = enemy->enemyInfo.position.x,
        .y = enemy->enemyInfo.position.y
    };
    return collisionRect;
}

Rectangle get_player_collision(Player* Player)
{
    Rectangle collisionRect = {
        .height = Player->playerStats.spriteInfo.scaledRect.height,
        .width = Player->playerStats.spriteInfo.scaledRect.width,
        .x = Player->playerStats.position.x,
        .y = Player->playerStats.position.y
    };
    return collisionRect;
}

Rectangle get_boss_collision(Boss* boss)
{
    Rectangle collisionRect = {
        .x = boss->bossInfo.spriteInfo.scaledRect.x - boss->bossInfo.spriteInfo.scaledRect.width / 2,
        .y = boss->bossInfo.spriteInfo.scaledRect.y - boss->bossInfo.spriteInfo.scaledRect.height / 2,
        .height = boss->bossInfo.spriteInfo.scaledRect.height,
        .width = boss->bossInfo.spriteInfo.scaledRect.width,
    };
    return collisionRect;

    
}

Rectangle get_bullet_collision(Bullet* bullet)
{
    return (Rectangle){
        bullet->position.x,
        bullet->position.y,
        bullet->sprite_size.scaledRect.width,
        bullet->sprite_size.scaledRect.height
    };
}

Rectangle get_bomb_collision(Bomb* bullet)
{
    return (Rectangle){
        bullet->position.x,
        bullet->position.y,
        bullet->sprite_size.scaledRect.width,
        bullet->sprite_size.scaledRect.height
    };
}

Rectangle get_perk_collision(perk* Perk)
{
    Rectangle collisionRect = {
        Perk->pos.x,
        Perk->pos.y,
        Perk->perkSprite.scaledRect.width,
        Perk->perkSprite.scaledRect.height
    };

    return collisionRect;
}

void update_collisions(Player* Player, BulletPool* enemyBulletPool, BulletPool* PlayerBulletPool, Boss* boss, EnemyPool* enemyPool, PerkPool* perks, PerkPool* bossPerks)
{
    #pragma region ENEMY <=> PLAYER
    if(Player->isInvulnerable == 0)
    {
        #pragma region ENEMIES COLLISION
        for(int i = 0; i < enemyPool->maxEnemies; i++)
        {
            if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;

            if(CheckCollisionRecs(get_player_collision(Player),get_enemy_collision(&enemyPool->enemies[i])))
            {
                Rectangle colPoint = GetCollisionRec(get_player_collision(Player),get_enemy_collision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                enemyPool->enemies[i].isDying = 1;
                enemyPool->enemies[i].active = 0;
                get_damage(Player, 5);
            }
        }
        #pragma endregion
    }
    #pragma endregion

    #pragma region BOSS BULLET => PLAYER
    if(Player->isInvulnerable == 0)
    {
        for(int i = 0; i < boss->bossInfo.bulletPool.maxBullets; i++)
        {
            if(boss->bossInfo.bulletPool.bullets[i].active == 0) continue;

            if(CheckCollisionRecs(get_player_collision(Player),get_bullet_collision(&boss->bossInfo.bulletPool.bullets[i])))
            {
                Rectangle colPoint = GetCollisionRec(get_player_collision(Player),get_bullet_collision(&boss->bossInfo.bulletPool.bullets[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                get_damage(Player,boss->bossInfo.bulletPool.bullets[i].damage);
                boss->bossInfo.bulletPool.bullets[i].active = 0;
                boss->bossInfo.bulletPool.bullets[i].position = VectorZero;
            }
        }
    }
    #pragma endregion

    #pragma region BOSS BOMBS => PLAYER
    if(Player->isInvulnerable == 0)
    {
        for(int i = 0; i < boss->bossInfo.bombPool.maxBombs; i++)
        {
            if(boss->bossInfo.bombPool.bomb[i].active == 0) continue;
            if(CheckCollisionRecs(get_player_collision(Player), get_bomb_collision(&boss->bossInfo.bombPool.bomb[i])))
            {
                get_damage(Player, 33.4f);
                boss->bossInfo.bombPool.bomb[i].active = 0;
                boss->bossInfo.bombPool.bomb[i].position = VectorZero;
                boss->bossInfo.bombPool.availableBombs++;
            }
        }
    }
    #pragma endregion

    #pragma region PLAYER BULLET => BOSS
    if(boss->active == 1 && boss->isDying == 0)
    {   
        for(int i = 0; i < PlayerBulletPool->maxBullets; i++)
        {
            if(boss->active == 0 || boss->isDying == 1) continue;
            if(PlayerBulletPool->bullets[i].active == 0) continue;
            if(CheckCollisionRecs(get_bullet_collision(&PlayerBulletPool->bullets[i]),get_boss_collision(boss)))
            {
                Rectangle colPoint = GetCollisionRec(get_bullet_collision(&PlayerBulletPool->bullets[i]),get_boss_collision(boss));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                get_boss_damage(boss,PlayerBulletPool->bullets[i].damage);
                PlayerBulletPool->bullets[i].active = 0;
                PlayerBulletPool->bullets[i].position = VectorZero;
            }
        }
        #pragma endregion

    #pragma region PLAYER BOMBS => BOSS
        for(int i = 0; i < Player->playerStats.bombPool.maxBombs; i++)
        {
            if(Player->playerStats.bombPool.bomb[i].active == 0) continue;
            if(CheckCollisionRecs(get_bomb_collision(&Player->playerStats.bombPool.bomb[i]), get_boss_collision(boss)))
            {
                get_boss_damage(boss, 25);
                Player->playerStats.bombPool.bomb[i].active = 0;
                Player->playerStats.bombPool.bomb[i].position = VectorZero;
                Player->playerStats.bombPool.availableBombs++;
            }
        }
        #pragma region
    }
    #pragma endregion

    #pragma endregion

    #pragma region ENEMY BULLET => PLAYER
    for(int i = 0; i < enemyBulletPool->maxBullets; i++)
    {
        if(enemyBulletPool->bullets[i].active == 0) continue;

        if(CheckCollisionRecs(get_player_collision(Player),get_bullet_collision(&enemyBulletPool->bullets[i])))
        {
            Rectangle colPoint = GetCollisionRec(get_player_collision(Player),get_bullet_collision(&enemyBulletPool->bullets[i]));
            Vector2 hitPoint = {
            colPoint.x + colPoint.width * 0.5f,
            colPoint.y + colPoint.height * 0.5f
            };
            DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
            get_damage(Player,enemyBulletPool->bullets[i].damage);
            enemyBulletPool->bullets[i].active = 0;
            enemyBulletPool->bullets[i].position = VectorZero;
        }
    }
    #pragma endregion

    #pragma region PERK <=> PLAYER
    for(int i = 0; i < perks->maxPerksOnScreen; i++)
    {
        if(perks->perksOnScreen[i].active == 0) continue;

        if(CheckCollisionRecs(get_player_collision(Player),get_perk_collision(&perks->perksOnScreen[i])))
        {
            perks->perksOnScreen[i].active = 0;
            switch((int)perks->perksOnScreen[i].type)
            {
                case 0:
                lives += 1;
                clamp_int(&lives,0,7);
                break;
                case 1:
                Player->numBullets += 1;
                clamp_int(&Player->numBullets,0,7);
                break;
                case 2:
                Player->playerStats.bombPool.availableBombs += 3;
                clamp_int(&Player->playerStats.bombPool.availableBombs,0,6);
                numBombs = Player->playerStats.bombPool.availableBombs;
                break;
            }
            memset(&perks->perksOnScreen[i], 0, sizeof(perks->perksOnScreen[i]));
        }
    }
    #pragma endregion

    #pragma region BOSSPERK <=> PLAYER
    for(int i = 0; i < bossPerks->maxPerksOnScreen; i++)
    {
        if(bossPerks->perksOnScreen[i].active == 0) continue;

        if(CheckCollisionRecs(get_player_collision(Player),get_perk_collision(&bossPerks->perksOnScreen[i])))
        {
            bossPerks->perksOnScreen[i].active = 0;
            switch((int)bossPerks->perksOnScreen[i].type)
            {
                case 0:
                lives += 1;
                clamp_int(&lives,0,7);
                break;
                case 1:
                Player->numBullets += 1;
                clamp_int(&Player->numBullets,0,7);
                break;
                case 2:
                Player->playerStats.bombPool.availableBombs += 3;
                clamp_int(&Player->playerStats.bombPool.availableBombs,0,6);
                numBombs = Player->playerStats.bombPool.availableBombs;
                break;
            }
            memset(&bossPerks->perksOnScreen[i], 0, sizeof(bossPerks->perksOnScreen[i]));
        }
    }
    #pragma endregion

    #pragma region ENEMY COLLISIONS

    for(int i = 0; i < enemyPool->maxEnemies; i++)
    {
        if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
        for(int j = 0; j < PlayerBulletPool->maxBullets; j++)
        {
            if(PlayerBulletPool->bullets[j].active == 0) continue;
            if(CheckCollisionRecs(get_bullet_collision(&PlayerBulletPool->bullets[j]),get_enemy_collision(&enemyPool->enemies[i])))
            {
                if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
                Rectangle colPoint = GetCollisionRec(get_bullet_collision(&PlayerBulletPool->bullets[j]),get_enemy_collision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                enemy_get_damage(&enemyPool->enemies[i],PlayerBulletPool->bullets[j].damage,&enemyPool->availablePerks);
                PlayerBulletPool->bullets[j].active = 0;
                PlayerBulletPool->bullets[j].position = VectorZero;
            }
        }
        for(int j = 0; j < Player->playerStats.bombPool.availableBombs; j++)
        {
            if(Player->playerStats.bombPool.bomb[j].active == 0) continue;
            if(CheckCollisionRecs(get_bomb_collision(&Player->playerStats.bombPool.bomb[j]),get_enemy_collision(&enemyPool->enemies[i])))
            {
                if(enemyPool->enemies[i].active == 0 || enemyPool->enemies[i].isDying == 1) continue;
                Rectangle colPoint = GetCollisionRec(get_bomb_collision(&Player->playerStats.bombPool.bomb[j]),get_enemy_collision(&enemyPool->enemies[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                enemy_get_damage(&enemyPool->enemies[i],Player->playerStats.bombPool.bomb[j].damage,&enemyPool->availablePerks);
                Player->playerStats.bombPool.bomb[j].active = 0;
                Player->playerStats.bombPool.bomb[j].position = VectorZero;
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
            if(CheckCollisionRecs(get_bullet_collision(&PlayerBulletPool->bullets[j]),get_bullet_collision(&enemyBulletPool->bullets[i])))
            {
                Rectangle colPoint = GetCollisionRec(get_bullet_collision(&PlayerBulletPool->bullets[j]),get_bullet_collision(&enemyBulletPool->bullets[i]));
                Vector2 hitPoint = {
                colPoint.x + colPoint.width * 0.5f,
                colPoint.y + colPoint.height * 0.5f
                };
                DrawTextureRec(Player->playerStats.atlas,explosionSprites->projExplosions[rand() % explosionSprites->maxSprites].sprite,hitPoint,WHITE);
                PlayerBulletPool->bullets[j].active = 0;
                enemyBulletPool->bullets[i].active = 0;
                enemyBulletPool->bullets[i].position = VectorZero;
                PlayerBulletPool->bullets[j].position = VectorZero;
            }
        }
    }

    #pragma endregion
}