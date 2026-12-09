#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

static int IsGamePaused = 1;
typedef struct explosionSprite explosionSprite;
typedef struct animation animation;


extern int lives;
extern int screenWidth;
extern int screenHeight;
extern int numBombs;
extern int score;
extern int difficultyLevel;
extern float difficultyTimer;
extern float deltaTime;
extern Sound difficultyIncrease;
extern Texture2D atlasTXT;
extern Vector2 screenScale; //based on 640x480
static Vector2 VectorZero = {0,0};
static Rectangle RectZero = {0,0,0,0};
extern explosionSprite* explosionSprites;

typedef enum 
{
    BANNER,
    MAINMENU,
    CHARACTERSELECTION,
    PAUSE,
    GAMEOVER
}toShow_UI;
extern toShow_UI UI_shown;

typedef struct
{
    Vector2 pos;
    Rectangle sprite;
    Rectangle scaledRect; 
    float scale;
}sprite;

struct explosionSprite
{
    sprite* projExplosions;
    sprite* planeExplosion;
    int maxSprites;
    int planeExplAnimFrames;
};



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

static int IsTextureAvailable(Rectangle textureRect)
{
    return textureRect.x == 0.0f && textureRect.y == 0.0f && textureRect.width == 0.0f && textureRect.height == 0.0f;
}

Rectangle getScaledRect(Rectangle sprite_size, float scale);

void updateScaledSpritePos(sprite* spriteToUpdate,Vector2 pos);

#endif