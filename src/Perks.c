#include "Perks.h"
#include "engine/Utility.h"

PerkPool initialize_perk_pool(perk perkSprites[], int maxPerks, int maxPerksOnScreen, double spawnChance, Texture2D atlas)
{
    PerkPool new_perkPool = {
        .availablePerks = (perk*)malloc(maxPerks * sizeof(perk)),
        .perksOnScreen = calloc(maxPerksOnScreen, sizeof(perk)),
        .maxPerks = maxPerks,
        .atlas = atlas,
        .maxPerksOnScreen = maxPerksOnScreen,
        .spawnChance = spawnChance
    };

    for(int i = 0; i < maxPerks; i++)
    {
        perkSprites[i].perkSprite.scaledRect = get_scaled_rect(perkSprites[i].perkSprite.sprite,perkSprites[i].perkSprite.scale);
        new_perkPool.availablePerks[i] = perkSprites[i];
        new_perkPool.availablePerks[i].active = 0;
        new_perkPool.availablePerks[i].pos = VectorZero;
        new_perkPool.availablePerks[i].type = perkSprites[i].type;
    }
    return new_perkPool;
}

void draw_perk(PerkPool perksToDraw)
{
    for(int i = 0; i < perksToDraw.maxPerksOnScreen; i++)
    {
        if(perksToDraw.perksOnScreen[i].active == 1)
        {
            DrawTexturePro(perksToDraw.atlas,perksToDraw.perksOnScreen[i].perkSprite.sprite,perksToDraw.perksOnScreen[i].perkSprite.scaledRect,VectorZero,0,WHITE);
        }
    }
}

void update_perk(PerkPool* perksToUpdate)
{
    for(int i = 0; i < perksToUpdate->maxPerksOnScreen; i++)
    {
        if(perksToUpdate->perksOnScreen[i].active == 1)
        {
            perksToUpdate->perksOnScreen[i].pos.y += 1;
            play_perk_animation(&perksToUpdate->perksOnScreen[i]);
            update_scaled_sprite_pos(&perksToUpdate->perksOnScreen[i].perkSprite,perksToUpdate->perksOnScreen[i].pos);
        }
    }
}

void play_perk_animation(perk* perkToAnimate)
{
    if (perkToAnimate == NULL || !perkToAnimate->active) return;
    if (perkToAnimate->anim.maxFrames <= 1 || perkToAnimate->anim.OGframeTime <= 0.0f) return;

    perkToAnimate->anim.frameTime -= deltaTime;
    if (perkToAnimate->anim.frameTime <= 0.0f)
    {
        perkToAnimate->anim.frameTime += perkToAnimate->anim.OGframeTime;
        if (perkToAnimate->anim.frameTime < 0.0f)
        {
            perkToAnimate->anim.frameTime = 0.0f;
        }

        perkToAnimate->anim.currentFrame++;
        if (perkToAnimate->anim.currentFrame >= perkToAnimate->anim.maxFrames)
        {
            perkToAnimate->anim.currentFrame = 0;
        }

        perkToAnimate->perkSprite.sprite.x = perkToAnimate->anim.frame.sprite.x;
        if(perkToAnimate->anim.invertAnimation == 0)
            perkToAnimate->perkSprite.sprite.y = perkToAnimate->anim.frame.sprite.y + (perkToAnimate->anim.frame.sprite.height * perkToAnimate->anim.currentFrame);
        else
            perkToAnimate->perkSprite.sprite.y = perkToAnimate->anim.frame.sprite.y - (perkToAnimate->anim.frame.sprite.height * perkToAnimate->anim.currentFrame);
        perkToAnimate->perkSprite.sprite.width = perkToAnimate->anim.frame.sprite.width;
        perkToAnimate->perkSprite.sprite.height = perkToAnimate->anim.frame.sprite.height;
    }
}

void spawn_perk(PerkPool* perksPool, Vector2 perkSpawnPos)
{
    for(int i = 0; i < perksPool->maxPerksOnScreen; i++)
    {
        if(perksPool->perksOnScreen[i].active == 0)
        {
            if(decimal_random(0,1) > perksPool->spawnChance) break;
            perk chosenPerk = perksPool->availablePerks[rand() % perksPool->maxPerks];
            perksPool->perksOnScreen[i] = chosenPerk;
            perksPool->perksOnScreen[i].type = (int)chosenPerk.type;
            perksPool->perksOnScreen[i].pos = perkSpawnPos;
            perksPool->perksOnScreen[i].active = 1;
            update_scaled_sprite_pos(&perksPool->perksOnScreen[i].perkSprite,perkSpawnPos);
            break;
        }
    }
}

void free_perks(PerkPool* perkPool)
{
    free(perkPool->perksOnScreen);
    free(perkPool->availablePerks);
    free(perkPool);
}