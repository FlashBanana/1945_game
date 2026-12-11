#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "Player.h"
#include "globals.h"
#include "UI/mainMenu.h"
#include "UI/pauseMenu.h"
#include "UI/gameOver.h"
#include "UI/gameScene.h"
#include "UI/characterSelection.h"

typedef struct
{
    mainMenu* mainMenu;
    pauseMenu* pauseMenu;
    gameOver* gameOver;
    gameScene* gameScene;
    characterSelectionMenu* characterSelectionMenu;
    sprite* arrowSprite;
    Texture2D atlas;
}UI;

UI initialize_UI(Texture2D atlas, mainMenu mainMenuSCN, pauseMenu pauseMenuSCN, gameOver gameOverSCN, gameScene gameSCN,characterSelectionMenu characterSelctionMenuSCN, sprite arrowSprite);

void draw_UI(UI* UI);

void update_UI(UI* UI,Player Player);

void free_UI(UI* ui);

#endif