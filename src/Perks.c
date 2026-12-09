#include "Perks.h"
#include "engine/Utility.h"

perkPool initialize_perkPool(perk perkSprites[], int maxPerks, int maxPerksOnScreen, double spawnChance, Texture2D atlas)
{
    perkPool new_perkPool = {
        .availablePerks = (perk*)malloc(maxPerks * sizeof(perk)),
        .perksOnScreen = calloc(maxPerksOnScreen, sizeof(perk)),
        .maxPerks = maxPerks,
        .atlas = atlas,
        .maxPerksOnScreen = maxPerksOnScreen,
        .spawnChance = spawnChance
    };

    for(int i = 0; i < maxPerks; i++)
    {
        perkSprites[i].perkSprite.scaledRect = getScaledRect(perkSprites[i].perkSprite.sprite,perkSprites[i].perkSprite.scale);
        new_perkPool.availablePerks[i] = perkSprites[i];
        new_perkPool.availablePerks[i].active = 0;
        new_perkPool.availablePerks[i].pos = VectorZero;
        new_perkPool.availablePerks[i].type = perkSprites[i].type;
    }
    return new_perkPool;
}

void draw_perk(perkPool perksToDraw)
{
    for(int i = 0; i < perksToDraw.maxPerksOnScreen; i++)
    {
        if(perksToDraw.perksOnScreen[i].active == 1)
        {
            DrawTexturePro(perksToDraw.atlas,perksToDraw.perksOnScreen[i].perkSprite.sprite,perksToDraw.perksOnScreen[i].perkSprite.scaledRect,VectorZero,0,WHITE);
        }
    }
}

void update_perk(perkPool* perksToUpdate)
{
    for(int i = 0; i < perksToUpdate->maxPerksOnScreen; i++)
    {
        if(perksToUpdate->perksOnScreen[i].active == 1)
        {
            perksToUpdate->perksOnScreen[i].pos.y += 1;
            playPerkAnimation(&perksToUpdate->perksOnScreen[i]);
            updateScaledSpritePos(&perksToUpdate->perksOnScreen[i].perkSprite,perksToUpdate->perksOnScreen[i].pos);
        }
    }
}

void playPerkAnimation(perk* perkToAnimate)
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

void spawnPerk(perkPool* perksPool, Vector2 perkSpawnPos)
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
            updateScaledSpritePos(&perksPool->perksOnScreen[i].perkSprite,perkSpawnPos);
            break;
        }
    }
}