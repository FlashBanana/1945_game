#ifndef PERKS_H
#define PERKS_H

#include "constants.h"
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
}perkPool;

perkPool initialize_perkPool(perk perkSprites[], int maxPerks, int maxPerksOnScreen, double spawnChance, Texture2D atlas);

void draw_perk(perkPool perkToDraw);

void update_perk(perkPool* perkToUpdate);

void playPerkAnimation(perk* perkToAnimate);

void spawnPerk(perkPool* perksPool, Vector2 perkSpawnPos);

#endif