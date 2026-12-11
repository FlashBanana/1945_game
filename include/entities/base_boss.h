#ifndef BASE_BOSS_H
#define BASE_BOSS_H

#include "VFX.h"
#include "entities/EntityStats.h"
#include "Utility.h"
#include "raymath.h"
#include "Perks.h"

typedef enum 
{
    FAN,
    ZIGZAG,
    CLOSING,
    AIMED
}attackType;

typedef struct
{
    int num_bullets;     // FAN: proiettili per raffica
    float duration;      // secondi totali dell'attacco
    Timer shotSpeed;     // timerDuration = intervallo tra emissioni
    attackType type;
}Attacks;                // tolto Info* bossInfo: puntava a una copia e non serviva

typedef struct
{
    int attacking;
    int current;         // indice in bossAttacks
    float elapsed;
    float emitCheck;     // countdown alla prossima emissione
    int burstCount;
}AttackState;

typedef struct
{
    int active;
    int isDying;
    int score;
    int maxAttacks;
    int direction;
    Vector2 playerPos;
    PerkPool bossPerkPool;
    Info bossInfo;
    Attacks* bossAttacks;
    AttackState attackState;
    Sound deathSound;
    Timer changeDirectionCheckTimer;
    Timer attackTimer;
}Boss;

Boss initialize_boss(int score, int maxAttacks, Info bossInfo, Sound bossDeath, PerkPool perks, Attacks bossAttacks[], Timer attackTimer, Timer changeDirectionCheckTimer);
void draw_boss(Boss boss);
void update_boss(Boss* boss, Vector2 playerPos);
void start_attacking(Boss* boss);
void get_boss_damage(Boss* boss, int damage);
void update_boss_attack(Boss* boss, BulletPool* pool, float dt);
void boss_fire(BulletPool* pool, Vector2 origin, float angleDeg);
void increase_boss_difficulty(Boss* boss);
void spawn_boss(Boss* boss);
void boss_fire_bomb(BombPool* pool, Vector2 origin, float angleDeg);
void free_boss(Boss* boss);
void increase_boss_difficulty(Boss* boss);

float calculate_fan_angle_deg(int bulletIndex, int numBullets, int burstCount);
float calculate_zigzag_wave(float elapsed);
Vector2 calculate_aimed_velocity(Vector2 muzzle, Vector2 playerPos, float speed);

#endif