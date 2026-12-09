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