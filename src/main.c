#include "Game.h"
#include "Collisions.h"
#define MAX_FRAME_SPEED 15

#define MIN_FRAME_SPEED 1

//------------------------------------------------------------------------------------

// Program main entry point

//------------------------------------------------------------------------------------
#pragma region FALLBACK
// void initializeGame(Game* game,Texture2D atlas)
// {   
//     Vector2 position = { 0.0f, 0.0f };
//     Rectangle frameRec = { 1.0f, 2.0f,35,35};
//     Vector2 test_pos = {0.0f, 0.0f};
//     //BULLETS
//     Vector2 defaultBulletDirection = {0,-1};
//     Rectangle defaultBulletFrame = {47,175,10,20};

//     //PLAYER
//     Vector2 playerPosition = {GetScreenWidth()/2 - 16,GetScreenHeight()/2 - 16};
//     Rectangle framePlayer = {5,400,62,63};
    
//     BulletPool playerBulletPool = instantiate(40,1,1,test_pos,atlas,defaultBulletFrame,test_pos);
//     player simone = initialize_player(3,3,playerPosition,atlas,framePlayer,default_proj,playerBulletPool);
    
//     // DEFAULT BUTTONS
//     button_UI playGameButton = { 
//         .button = {
//             {
//                 (GetScreenWidth()/2) - 32,GetScreenHeight() / 3},
//                 {578,384,102,23}
//             },
//             .btnState = 0,
//             .buttonHover = NULL,
//             .buttonSelect = goToCharSelection
//         };
//     button_UI quitGameButton = { {{(GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 30},{578,384,102,23}},0,NULL,quitGame};
//     button_UI restartGameButton = { {{(GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 60},{576,496,76,14}},0,NULL,initializeGame};
//     button_UI resumeButton = { {{(GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 60},{576,496,76,14}},0,NULL,resumeGame};
//     #pragma region initializing mainMenu

//     Rectangle menuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
//     button_UI buttons[2] = {playGameButton, quitGameButton};
//     mainMenu_UI mainMenu = initialize_mainMenu(menuSize,RectZero,buttons,2);

//     #pragma endregion

//     #pragma region initializing pauseMenu
//     Rectangle pauseMenuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
//     //button_UI playGameButton = { {{(GetScreenWidth()/2) - 32,GetScreenHeight() / 3},{578,384,102,23}},0,NULL,resumeGame};
//     //button_UI quitGameButton = { {{(GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 30},{578,384,102,23}},0,NULL,quitGame};
//     button_UI pauseMenubuttons[3] = {resumeButton, quitGameButton, restartGameButton};
//     pauseMenu_UI pauseMenu = initialize_pauseMenu(pauseMenuSize,RectZero,pauseMenubuttons,3);
//     #pragma endregion

//     #pragma region initializing character selection menu

//     Rectangle charSelMenuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
//     button_UI character1 = { {{(GetScreenWidth()/3) - 64,GetScreenHeight() / 2.5f},{5,400,62,62}},0,NULL,selectCharacter};
//     button_UI character2 = { {{(GetScreenWidth()/3),GetScreenHeight() / 2.5f},{268,400,62,62}},0,NULL,selectCharacter};
//     button_UI characters[2] = { character1, character2 };
//     characterSelectionMenu_UI charSelMenu = initialize_characterMenu(charSelMenuSize,RectZero,characters,2);

//     #pragma endregion

//     #pragma region initializing gameOver menu
//     sprite gameOverSprite = {{(GetScreenWidth() / 2) - 49,100},{301,499,98,18}};
//     button_UI gameOverButtons[3] = {playGameButton,quitGameButton,restartGameButton};
//     gameOver_UI gameOver = initialize_gameOver(gameOverSprite,gameOverButtons,3);
//     #pragma endregion

//     #pragma region initializing banner UI

//     Rectangle borderRect = {0,GetScreenHeight() - 150,GetScreenWidth(), 150};
//     Rectangle innerRect = {0,GetScreenHeight() - 150,GetScreenWidth(), 150};
//     Rectangle healthBorderRect = {100,GetScreenHeight() - 50,200, 20};
//     Rectangle healthInnerRect = {100,GetScreenHeight() - 50,200, 20};
//     sprite lifeIcon = {{32,GetScreenHeight() - 125},{136,202,31,31}};
//     sprite bannerIcon = {{GetScreenWidth() - 150,GetScreenHeight() - 150},{704,405,112,55}};
//     banner_UI banner = initialize_banner(borderRect,innerRect,healthBorderRect,healthInnerRect,bannerIcon,lifeIcon,lives,simone.health);

//     #pragma endregion

//     #pragma region initializing UI
//     sprite arrowSprite = {{0,0}, {568,384,8,23}};
//     UI userInterface = initialize_UI(atlas,mainMenu,pauseMenu,gameOver,banner,charSelMenu,arrowSprite);
//     #pragma endregion

//     //MAP
//     Vector2 positionmap = {0.0f,0.0f};
//     Rectangle frameWater = {268.0f, 367.0f, 32,32};
//     Rectangle frameIsland1 = {105.0f, 500.0f, 61,64};
//     Rectangle frameIsland2 = {169.0f, 500.0f, 61,64};
//     Rectangle frameIsland3 = {235.0f, 500.0f, 61,64};
//     Rectangle frameMap[4] = {
//         frameWater,
//         frameIsland1,
//         frameIsland2,
//         frameIsland3
//     };
//     int sprites_count = (int)(sizeof(frameMap) / sizeof(frameMap[0]));
//     MapPool map = initialize_map(GetScreenWidth(),GetScreenHeight(),atlas,frameMap,sprites_count,positionmap);

//     //ENEMY
//     BulletPool enemyBulletPool = instantiate(40,1,1,test_pos,atlas,defaultBulletFrame,test_pos);
//     Rectangle enemy_sprite_0 = {4,4,32,32};
//     Rectangle enemy_sprite_1 = {4,37,32,32};
//     Rectangle enemy_sprite_2 = {4,70,32,32};
//     Rectangle enemy_sprite_3 = {4,103,32,32};
//     Rectangle enemy_sprite_4 = {4,136,32,32};
//     Rectangle enemy_sprites[5] = {
//         enemy_sprite_0,
//         enemy_sprite_1,
//         enemy_sprite_2,
//         enemy_sprite_3,
//         enemy_sprite_4
//     };

//     Vector2 playerRect = {simone.sprite_size.width,simone.sprite_size.height};
//     EnemyPool enemy = initialize_enemy(5,1,5,atlas,5,enemy_sprites,playerRect,enemyBulletPool);

//     game->Player = simone;
//     game->enemyPool = enemy;
//     game->map = map;
//     game->userInterface = userInterface;
// }
#pragma endregion



int main(void)
{
srand(time(NULL));

//--------------------------------------------------------------------------------------


InitWindow(screenWidth, screenHeight, "raylib [textures] example - sprite animation");
InitAudioDevice();
const char* appDir = GetApplicationDirectory();

Texture2D atlas = LoadTexture("bin/resources/images/1945_atlas.png");
Sound difficultyIncrease = LoadSound("bin/resources/SFX/difficultyIncrease.mp3");

// Initialization
Game* gameManager = calloc(1, sizeof(*gameManager));
initializeGame(gameManager,atlas);

TraceLog(LOG_INFO, "App directory: %s", appDir);

ChangeDirectory(appDir);


// Load spritesheet animation, 6 frames width
int currentFrame = 0;
int framesCounter = 0;
int framesSpeed = 8; // Number of spritesheet frames shown by second

SetTargetFPS(60); // Set our game to run at 60 frames-per-second

// Main game loop

while (!WindowShouldClose()) // Detect window close button or ESC key
{
    BeginDrawing();
    deltaTime = GetFrameTime();
    draw_map(&gameManager->map);
    update_map(&gameManager->map);
    switch(UI_shown)
    {
        case MAINMENU:
        draw_UI(&gameManager->userInterface);
        update_UI(&gameManager->userInterface,gameManager->Player);
        break;

        case PAUSE:
        draw_UI(&gameManager->userInterface);
        update_UI(&gameManager->userInterface,gameManager->Player);
        break;

        case GAMEOVER:
        draw_UI(&gameManager->userInterface);
        update_UI(&gameManager->userInterface,gameManager->Player);
        break;

        case CHARACTERSELECTION:
        draw_UI(&gameManager->userInterface);
        update_UI(&gameManager->userInterface,gameManager->Player);
        break;

        case BANNER:
        #pragma region GAME NOT PAUSED
        // Update

        //----------------------------------------------------------------------------------

        // framesCounter++;

        // if (framesCounter >= (60/framesSpeed))

        // {

        // framesCounter = 0;

        // currentFrame++;

        // if (currentFrame > 5) currentFrame = 0;

        // frameRec.x = 2 + (float)currentFrame*33;

        // }

        // Control frames speed

        if(IsKeyDown(KEY_P)) UI_shown = PAUSE;

        if (IsKeyPressed(KEY_RIGHT)) framesSpeed++;

        else if (IsKeyPressed(KEY_LEFT)) framesSpeed--;

        if (framesSpeed > MAX_FRAME_SPEED) framesSpeed = MAX_FRAME_SPEED;

        else if (framesSpeed < MIN_FRAME_SPEED) framesSpeed = MIN_FRAME_SPEED;

        //----------------------------------------------------------------------------------

        // Draw

        //----------------------------------------------------------------------------------
        
        difficultyTimer += deltaTime;
        if(difficultyTimer >= 5.0f)
        {
            increase_enemy_stats(&gameManager->enemyPool);
            difficultyTimer = 0.0f;
            difficultyLevel += 1;
            PlaySound(difficultyIncrease);
            animate_difficulty(gameManager->userInterface.gameScene);
        }
        ClearBackground(RAYWHITE);
        draw_UI(&gameManager->userInterface);
        draw_perk(gameManager->enemyPool.availablePerks);
        draw_player(&gameManager->Player);
        draw_enemy(&gameManager->enemyPool);

        //DrawTexture(texture, 15, 40, WHITE)
        
        draw_bullet(&gameManager->Player.playerBulletPool);
        draw_bullet(&gameManager->enemyPool.bulletPool);
        draw_bomb(&gameManager->Player.playerBombPool);
        update_enemy(&gameManager->enemyPool,gameManager->Player.position,GetFrameTime());
        update_player(&gameManager->Player,GetFrameTime());
        update_UI(&gameManager->userInterface,gameManager->Player);
        update_bullet(&gameManager->Player.playerBulletPool);
        update_bullet(&gameManager->enemyPool.bulletPool);
        update_bomb(&gameManager->Player.playerBombPool);
        update_collisions(&gameManager->Player,&gameManager->enemyPool.bulletPool,&gameManager->Player.playerBulletPool,&gameManager->enemyPool,&gameManager->enemyPool.availablePerks);
        update_perk(&gameManager->enemyPool.availablePerks);

    #pragma endregion
        break;
    }   

EndDrawing();

//----------------------------------------------------------------------------------

}
// De-Initialization
//-------------------------------------------------------------------------------------

UnloadTexture(atlas); // Texture unloading

CloseWindow(); // Close window and OpenGL context

//--------------------------------------------------------------------------------------


return 0;

}