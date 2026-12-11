#ifndef PERKS_H
#define PERKS_H

#include "globals.h"
#include <stdlib.h>
#include "engine/spriteRenderer.h"
#include "engine/VFX.h"

typedef enum
{
    LIFE,
    MOREBULLET,
    BOMBS
}perkType;

typedef struct
{
    sprite perkSprite;
    Vector2 pos;
    perkType type;
    animation anim;
    int active;
}perk;

typedef struct
{
    int maxPerks;
    int maxPerksOnScreen;
    double spawnChance; //it has to be between 0 and 1
    Texture2D atlas;
    perk* availablePerks;
    perk* perksOnScreen;
}PerkPool;

PerkPool initialize_perk_pool(perk perkSprites[], int maxPerks, int maxPerksOnScreen, double spawnChance, Texture2D atlas);

void draw_perk(PerkPool perkToDraw);

void update_perk(PerkPool* perkToUpdate);

void play_perk_animation(perk* perkToAnimate);

void spawn_perk(PerkPool* perksPool, Vector2 perkSpawnPos);

void free_perks(PerkPool* perkPool);

#endif