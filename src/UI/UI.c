#include "UI.h"

#pragma region INITIALIZE WHOLE UI
UI initialize_UI(Texture2D atlas, mainMenu mainMenuSCN, pauseMenu pauseMenuSCN, gameOver gameOverSCN, gameScene gameSCN,characterSelectionMenu characterSelctionMenuSCN, sprite arrowSprite)
{
    UI UserInterface = {0};
    UserInterface.atlas = atlas;

    mainMenu* mainMenuPtr = calloc(1, sizeof(*mainMenuPtr));
    if (mainMenuPtr != NULL)
    {
        *mainMenuPtr = mainMenuSCN;
    }
    UserInterface.mainMenu = mainMenuPtr;

    pauseMenu* pauseMenuPtr = calloc(1, sizeof(*pauseMenuPtr));
    if (pauseMenuPtr != NULL)
    {
        *pauseMenuPtr = pauseMenuSCN;
    }
    UserInterface.pauseMenu = pauseMenuPtr;

    gameOver* gameOverPtr = calloc(1, sizeof(*gameOverPtr));
    if (gameOverPtr != NULL)
    {
        *gameOverPtr = gameOverSCN;
    }
    UserInterface.gameOver = gameOverPtr;

    gameScene* gameScenePtr = calloc(1, sizeof(*gameScenePtr));
    if (gameScenePtr != NULL)
    {
        *gameScenePtr = gameSCN;
    }
    UserInterface.gameScene = gameScenePtr;

    characterSelectionMenu* charSelPtr = calloc(1, sizeof(*charSelPtr));
    if (charSelPtr != NULL)
    {
        *charSelPtr = characterSelctionMenuSCN;
    }
    UserInterface.characterSelectionMenu = charSelPtr;

    sprite* arrowPtr = calloc(1, sizeof(*arrowPtr));
    if (arrowPtr != NULL)
    {
        *arrowPtr = arrowSprite;
    }
    UserInterface.arrowSprite = arrowPtr;

    return UserInterface;
}
#pragma endregion
#pragma endregion

void draw_UI(UI* UI)
{
    switch(UI_shown)
    {
        #pragma region BANNER UI
        case BANNER:
        draw_game_scene(*UI->gameScene);    
        break;
        #pragma endregion
        
        #pragma region MAINMENU UI
        case MAINMENU:
        draw_main_menu(*UI->mainMenu);
        break;
        #pragma endregion

        #pragma region GAMEOVER UI
        case GAMEOVER:
        draw_game_over(*UI->gameOver);
        break;
        #pragma endregion

        #pragma region PAUSEMENU UI
        case PAUSE:
        draw_pause_menu(*UI->pauseMenu);
        break;
        #pragma endregion

        #pragma region CHARACTER SELECTION UI
        case CHARACTERSELECTION:
        draw_character_selection(*UI->characterSelectionMenu);    
        break;
        #pragma endregion
        }
}

void update_UI(UI* UI,Player Player)
{
    switch(UI_shown)
    {
        case BANNER:
        update_game_scene(UI->gameScene, Player.playerStats.health);
        break;
        case MAINMENU:
        update_main_menu(UI->mainMenu);
        break;
        case GAMEOVER:
        update_game_over(UI->gameOver);
        break;
        case PAUSE:
        update_pause_menu(UI->pauseMenu);
        break;
        case CHARACTERSELECTION:
        update_character_selection(UI->characterSelectionMenu, UI->arrowSprite);
        break;
    }
}

void free_UI(UI* ui)
{
if (ui == NULL) return;
free(ui->mainMenu);
free(ui->pauseMenu);
free(ui->gameOver);
free(ui->gameScene);
free(ui->characterSelectionMenu);
free(ui->arrowSprite);
*ui = (UI){0};
}