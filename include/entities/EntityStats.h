#ifndef ENTITYSTATS_H
#define ENTITYSTATS_H

#include "engine/spriteRenderer.h"
#include "engine/Utility.h"
#include "engine/VFX.h"
#include "Weapons/Bombs.h"
#include "Bullet.h"

typedef struct
{
    Timer shotTimer;
    Timer bombTimer;
    Timer invulnerabilityTimer;
    Vector2 bulletDirection;
    Vector2 position;
    Texture2D atlas;
    sprite spriteInfo;
    sprite* multiSpriteInfo;
    animation entityAnim;
    BulletPool bulletPool;
    BombPool bombPool;
    int health;
    int maxHealth;
    int maxSprites;
    float speed;
    float shotSpeed;
    float damage;
}Info;

#endif