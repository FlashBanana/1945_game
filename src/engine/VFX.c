#include "VFX.h"

explosionSprite* initialize_explosions(sprite proj_explosions[],int projCount,sprite planeExplosion,int planeExplAnimFrames)
{
    if (proj_explosions == NULL || projCount <= 0) return NULL;

    explosionSprite* explosions = calloc(1, sizeof(*explosions));
    if (explosions == NULL) return NULL;

    explosions->maxSprites = projCount;
    explosions->projExplosions = calloc((size_t)projCount, sizeof(*explosions->projExplosions));
    explosions->planeExplosion = calloc(1, sizeof(*explosions->planeExplosion));
    explosions->planeExplAnimFrames = planeExplAnimFrames;

    if (explosions->projExplosions == NULL || explosions->planeExplosion == NULL)
    {
        free(explosions->projExplosions);
        free(explosions->planeExplosion);
        free(explosions);
        return NULL;
    }

    for (int i = 0; i < projCount; i++)
    {
        explosions->projExplosions[i] = proj_explosions[i];
    }
    *explosions->planeExplosion = planeExplosion;

    return explosions;
}

int playPlaneExplosion(Texture2D atlas, Vector2 pos, Vector2 targetSize,int* currFrame, Timer* frameTimer, float deltaTime)
{
    const sprite* expl = explosionSprites->planeExplosion;

    Vector2 drawPos =
    {
        pos.x - ((expl->sprite.width  - targetSize.x) / 2),
        pos.y - ((expl->sprite.height - targetSize.y) / 2)
    };
    Rectangle frame =
    {
        expl->sprite.x + (expl->sprite.width + 16) * (*currFrame),
        expl->sprite.y,
        expl->sprite.width,
        expl->sprite.height
    };
    DrawTextureRec(atlas, frame, drawPos, WHITE);

    frameTimer->timerCheck -= deltaTime;
    if (frameTimer->timerCheck < 0.0f)
    {
        (*currFrame)++;
        frameTimer->timerCheck = frameTimer->timerDuration;
    }

    if (*currFrame >= explosionSprites->planeExplAnimFrames)
    {
        *currFrame = 0;
        frameTimer->timerCheck = frameTimer->timerDuration;
        return 1; // finita
    }
    return 0;
}

void free_explosions(explosionSprite* explosions)
{
    free(explosions->planeExplosion);
    free(explosions->projExplosions);
    free(explosions);
}