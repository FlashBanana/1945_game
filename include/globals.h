#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "raylib.h"

static int IsGamePaused = 1;
extern int lives;
extern int screenWidth;
extern int screenHeight;
extern int numBombs;
extern int score;
extern int difficultyLevel;
extern int quitRequested;
extern float difficultyTimer;
extern float deltaTime;
extern Sound difficultyIncrease;
extern Texture2D atlasTXT;
extern Vector2 screenScale; //based on 640x480
static Vector2 VectorZero = {0,0};
static Rectangle RectZero = {0,0,0,0};


typedef enum 
{
    BANNER,
    MAINMENU,
    CHARACTERSELECTION,
    PAUSE,
    GAMEOVER
}toShow_UI;
extern toShow_UI UI_shown;

#endif