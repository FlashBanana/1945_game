#ifndef VFX_H
#define VFX_H

#include "engine/spriteRenderer.h"
#include "engine/Utility.h"

typedef struct animation animation;
typedef struct explosionSprite explosionSprite;
extern Sound planeExplosionSFX;
struct explosionSprite
{
    sprite* projExplosions;
    sprite* planeExplosion;
    int maxSprites;
    int planeExplAnimFrames;
};
extern explosionSprite* explosionSprites;


struct animation
{
    int maxFrames; // number of max frames to show
    int currentFrame;
    int invertAnimation;
    float frameTime; // time between each frame
    float OGframeTime; // support variable needed to reset timer when it ends
    sprite frame; // to understand if it should be an array/pointer or just scale the x position of the first frame of animation
    void (*playAnimation)(void* item);
};

explosionSprite* initialize_explosions(sprite proj_explosions[],int projCount,sprite planeExplosion, int planeExplAnimFrames);
int playPlaneExplosion(Texture2D atlas, Vector2 pos, Vector2 targetSize, int* currFrame, Timer* frameTimer, float deltaTime);
void free_explosions(explosionSprite* explosions);
#endif