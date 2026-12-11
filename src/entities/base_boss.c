#include "base_boss.h"
#include <math.h>
#define BOSS_BULLET_SPEED     3.0f
#define BOSS_FAN_SPREAD       150.0f
#define BOSS_ZIGZAG_AMPLITUDE 35.0f   
#define BOSS_ZIGZAG_FREQ      0.6f    
#define BOSS_CLOSE_START_ANGLE 65.0f  
#define BOSS_CLOSE_END_ANGLE   15.0f  

Boss initialize_boss(int score,int maxAttacks, Info bossInfo, Sound deathSound, PerkPool perks, Attacks bossAttacks[], Timer attackTimer, Timer changeDirectionCheckTimer)
{
    Boss boss = {
        .active = 0,
        .attackTimer = attackTimer,
        .bossInfo = bossInfo,
        .score = score,
        .isDying = 0,
        .maxAttacks = maxAttacks,
        .bossAttacks = calloc(maxAttacks,sizeof(Attacks)),
        .changeDirectionCheckTimer = changeDirectionCheckTimer,
        .deathSound = deathSound
    };
    boss.bossPerkPool = perks;
    boss.bossInfo.position.x = (screenWidth / 2) - get_sprite_center(boss.bossInfo.spriteInfo).x;
    boss.bossInfo.spriteInfo.scaledRect = get_scaled_rect(boss.bossInfo.spriteInfo.sprite,boss.bossInfo.spriteInfo.scale);
    update_scaled_sprite_pos(&boss.bossInfo.spriteInfo,boss.bossInfo.position);
    
    for(int i = 0; i < maxAttacks; i++)
    {
        boss.bossAttacks[i] = bossAttacks[i];
    }

    return boss;
}

void spawn_boss(Boss* boss)
{
    boss->bossInfo.position.y = -boss->bossInfo.position.y - 50;
    boss->bossInfo.position.x = boss->bossInfo.position.x = (screenWidth / 2) - get_sprite_center(boss->bossInfo.spriteInfo).x;
    boss->bossInfo.health = boss->bossInfo.maxHealth;
    update_scaled_sprite_pos(&boss->bossInfo.spriteInfo,boss->bossInfo.position);
    boss->active = 1;
    boss->isDying = 0;
}

void get_boss_damage(Boss* boss, int damage)
{
    boss->bossInfo.health -= damage;
    if(boss->bossInfo.health <= 0)
    {
        PlaySound(boss->deathSound);
        spawn_perk(&boss->bossPerkPool,(Vector2){.x = (screenWidth/2) - boss->bossPerkPool.availablePerks->perkSprite.scaledRect.width, .y = (screenHeight/2) - boss->bossPerkPool.availablePerks->perkSprite.scaledRect.height});
        score += boss->score;
        boss->active = 0;
        boss->isDying = 1;
        return;
    }
}

void draw_boss(Boss boss)
{
    if(boss.active == 1)
    {
        DrawTexturePro(boss.bossInfo.atlas,boss.bossInfo.spriteInfo.sprite,boss.bossInfo.spriteInfo.scaledRect,get_sprite_center(boss.bossInfo.spriteInfo),180,WHITE);
    }
}

void update_boss(Boss* boss, Vector2 playerPos)
{
    if(boss->active == 1)
    {
        boss->playerPos = playerPos;
        if(boss->bossInfo.position.y <= get_sprite_center(boss->bossInfo.spriteInfo).y)
        {
            boss->bossInfo.position.y += boss->bossInfo.speed;
            update_scaled_sprite_pos(&boss->bossInfo.spriteInfo,boss->bossInfo.position);
        }
        else
        {
            boss->bossInfo.position.x += boss->direction * boss->bossInfo.speed;
            clamp_float(&boss->bossInfo.position.x,boss->bossInfo.spriteInfo.scaledRect.width,screenWidth - boss->bossInfo.spriteInfo.scaledRect.width);
            update_scaled_sprite_pos(&boss->bossInfo.spriteInfo,boss->bossInfo.position);
            boss->changeDirectionCheckTimer.timerElapsed += deltaTime;
            update_boss_attack(boss, &boss->bossInfo.bulletPool, deltaTime);
            if(boss->changeDirectionCheckTimer.timerElapsed >= boss->changeDirectionCheckTimer.timerCheck)
            {
                boss->direction = (rand() % 3) - 1;
                boss->changeDirectionCheckTimer.timerElapsed = 0.0f;
            }
        }
    }
}

void boss_fire(BulletPool* pool, Vector2 origin, float angleDeg)
{
    float r = angleDeg * DEG2RAD;
    spawn_bullet(pool, origin, (Vector2){ cosf(r) * BOSS_BULLET_SPEED, sinf(r) * BOSS_BULLET_SPEED });
}

void start_attacking(Boss* boss)
{
    if (boss->maxAttacks <= 0) return;
    AttackState* st = &boss->attackState;
    st->current = rand() % boss->maxAttacks;
    st->attacking = 1;
    st->elapsed = 0.0f;
    st->emitCheck = 0.0f;
    st->burstCount = 0;
}

void update_boss_attack(Boss* boss, BulletPool* pool, float dt)
{
    AttackState* st = &boss->attackState;
    if (boss->isDying || boss->maxAttacks <= 0) return;
    TraceLog(LOG_INFO,"Is attacking: %f", boss->attackTimer.timerCheck);

    if (!st->attacking)
    {
        boss->attackTimer.timerCheck -= dt;
        if (boss->attackTimer.timerCheck <= 0) start_attacking(boss);
        return;
    }

    Attacks* atk = &boss->bossAttacks[st->current];
    st->elapsed += dt;
    st->emitCheck -= dt;

    if (st->elapsed >= atk->duration)
    {
        st->attacking = 0;
        boss->attackTimer.timerCheck = boss->attackTimer.timerDuration;
        return;
    }
    if (st->emitCheck > 0) return;
    st->emitCheck = atk->shotSpeed.timerDuration;

    Rectangle r = boss->bossInfo.spriteInfo.scaledRect;
    Vector2 muzzle = { r.x, r.y + r.height / 2 };

    switch (atk->type)
    {
        case FAN:
        {
            int n = atk->num_bullets > 1 ? atk->num_bullets : 2;
            float step = BOSS_FAN_SPREAD / (n - 1);
            float shift = (st->burstCount % 2) * step * 0.5f;
            
            for (int i = 0; i < n; i++)
            boss_fire_bomb(&boss->bossInfo.bombPool, muzzle, 90.0f - BOSS_FAN_SPREAD / 2 + i * step + shift);
            st->burstCount++;
        } break;

        case ZIGZAG:
        {
            float wave = BOSS_ZIGZAG_AMPLITUDE * sinf(st->elapsed * 2.0f * PI * BOSS_ZIGZAG_FREQ);
            PlaySound(boss->bossInfo.bulletPool.bulletSounds[rand() % boss->bossInfo.bulletPool.maxBulletSounds]);
            boss_fire(pool, muzzle, 90.0f + wave);
            boss_fire(pool, muzzle, 90.0f - wave);
        } break;

        case CLOSING:
        {
            float p = st->elapsed / atk->duration;
            float phi = (BOSS_CLOSE_START_ANGLE + p * (BOSS_CLOSE_END_ANGLE - BOSS_CLOSE_START_ANGLE)) * DEG2RAD;
            Vector2 base = boss->bossInfo.bulletDirection;
            PlaySound(boss->bossInfo.bulletPool.bulletSounds[rand() % boss->bossInfo.bulletPool.maxBulletSounds]);
            spawn_bullet(pool, muzzle, Vector2Rotate(base,  phi));
            spawn_bullet(pool, muzzle, Vector2Rotate(base, -phi));
        } break;
        case AIMED:
        {
            Vector2 d = { boss->playerPos.x - muzzle.x, boss->playerPos.y - muzzle.y };
            float len = sqrtf(d.x * d.x + d.y * d.y);
            if (len > 0.001f)
            {
                PlaySound(boss->bossInfo.bulletPool.bulletSounds[rand() % boss->bossInfo.bulletPool.maxBulletSounds]);
                d.x = d.x / len * BOSS_BULLET_SPEED;
                d.y = d.y / len * BOSS_BULLET_SPEED;
                spawn_bullet(pool, muzzle, d);
            }
        } break;
    }
}

void boss_fire_bomb(BombPool* pool, Vector2 origin, float angleDeg)
{
    PlaySound(pool->bombSound);
    float r = angleDeg * DEG2RAD;
    spawn_bomb(pool, origin, (Vector2){ cosf(r) * 1, sinf(r) * 1 },0);
}

void free_boss(Boss* boss)
{
    if (boss == NULL) return;
    free_bullet_pool(&boss->bossInfo.bulletPool);
    free_bomb_pool(&boss->bossInfo.bombPool);
    free(boss->bossAttacks);
    *boss = (Boss){0};
}

void increase_boss_difficulty(Boss* boss)
{
    boss->bossInfo.maxHealth *= 1 + (0.15 * difficultyLevel);
    boss->bossInfo.speed *= 1 + (0.15 * difficultyLevel);
    clamp_float(&boss->bossInfo.speed,0,5);
    boss->score *= 1 + (0.15f * difficultyLevel);
}

float calculate_fan_angle_deg(int bulletIndex, int numBullets, int burstCount)
{
    int n = numBullets > 1 ? numBullets : 2;
    float step = BOSS_FAN_SPREAD / (float)(n - 1);
    float shift = (burstCount % 2) * step * 0.5f;
    return 90.0f - BOSS_FAN_SPREAD / 2.0f + (float)bulletIndex * step + shift;
}

float calculate_zigzag_wave(float elapsed)
{
    return BOSS_ZIGZAG_AMPLITUDE * sinf(elapsed * 2.0f * PI * BOSS_ZIGZAG_FREQ);
}

Vector2 calculate_aimed_velocity(Vector2 muzzle, Vector2 playerPos, float speed)
{
    Vector2 d = { playerPos.x - muzzle.x, playerPos.y - muzzle.y };
    float len = sqrtf(d.x * d.x + d.y * d.y);
    if (len <= 0.001f)
    {
        return (Vector2){ 0.0f, 0.0f };
    }
    return (Vector2){
        (d.x / len) * speed,
        (d.y / len) * speed
    };
}