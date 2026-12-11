#include "Game.h"
#include "Collisions.h"
#define MAX_FRAME_SPEED 15

#define MIN_FRAME_SPEED 1

int main(void)
{
srand(time(NULL));

//--------------------------------------------------------------------------------------


InitWindow(screenWidth, screenHeight, "raylib [textures] example - sprite animation");
InitAudioDevice();
const char* appDir = GetApplicationDirectory();

Texture2D atlas = LoadTexture("resources/images/1945_atlas.png");
Sound difficultyIncrease = LoadSound("resources/SFX/difficultyIncrease.mp3");
Music backgroundMusic = LoadMusicStream("resources/SFX/background.mp3");
PlayMusicStream(backgroundMusic);
// Initialization
Game* gameManager = calloc(1, sizeof(*gameManager));
initialize_game(gameManager,atlas);

TraceLog(LOG_INFO, "App directory: %s", appDir);

ChangeDirectory(appDir);

SetTargetFPS(60); // Set our game to run at 60 frames-per-second

// Main game loop

while (!WindowShouldClose() && !quitRequested) // Detect window close button or ESC key
{
    UpdateMusicStream(backgroundMusic);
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

        if(IsKeyDown(KEY_P)) UI_shown = PAUSE;

        // Draw
        
        difficultyTimer += deltaTime;
        if(difficultyTimer >= 30.0f)
        {
            increase_enemy_stats(&gameManager->enemyPool);
            increase_boss_difficulty(&gameManager->boss);
            difficultyTimer = 0.0f;
            difficultyLevel += 1;
            PlaySound(difficultyIncrease);
            animate_difficulty(gameManager->userInterface.gameScene);
        }
        if(gameManager->boss.active == 0)
        {
            bossSpawnTimer.timerElapsed += deltaTime;
            if(bossSpawnTimer.timerElapsed >= bossSpawnTimer.timerCheck)
            {
                spawn_boss(&gameManager->boss);
                bossSpawnTimer.timerElapsed = 0.0f;
            }
        }
        

        ClearBackground(RAYWHITE);
        
        draw_enemy(&gameManager->enemyPool);
        draw_perk(gameManager->enemyPool.availablePerks);
        draw_perk(gameManager->boss.bossPerkPool);
        draw_player(&gameManager->Player);
        draw_boss(gameManager->boss);
        draw_bullet(&gameManager->Player.playerStats.bulletPool);
        draw_bullet(&gameManager->enemyPool.enemyPoolInfo.bulletPool);
        draw_bullet(&gameManager->boss.bossInfo.bulletPool);
        draw_bomb(&gameManager->Player.playerStats.bombPool);
        draw_bomb(&gameManager->boss.bossInfo.bombPool);
        draw_UI(&gameManager->userInterface);
        
        update_enemy(&gameManager->enemyPool,gameManager->Player.playerStats.position,GetFrameTime());
        update_boss(&gameManager->boss,gameManager->Player.playerStats.position);
        update_player(&gameManager->Player,GetFrameTime());
        update_UI(&gameManager->userInterface,gameManager->Player);
        update_bullet(&gameManager->Player.playerStats.bulletPool);
        update_bullet(&gameManager->enemyPool.enemyPoolInfo.bulletPool);
        update_bullet(&gameManager->boss.bossInfo.bulletPool);
        update_bomb(&gameManager->Player.playerStats.bombPool);
        update_bomb(&gameManager->boss.bossInfo.bombPool);
        update_collisions(&gameManager->Player,&gameManager->enemyPool.enemyPoolInfo.bulletPool,&gameManager->Player.playerStats.bulletPool,&gameManager->boss,&gameManager->enemyPool,&gameManager->enemyPool.availablePerks,&gameManager->boss.bossPerkPool);
        update_perk(&gameManager->enemyPool.availablePerks);
        update_perk(&gameManager->boss.bossPerkPool);

    #pragma endregion
        break;
    }   

EndDrawing();

}

free_game(gameManager);
UnloadTexture(atlas);
StopMusicStream(backgroundMusic);
UnloadMusicStream(backgroundMusic);
CloseAudioDevice();
CloseWindow();   

UnloadTexture(atlas); // Texture unloading

CloseWindow(); // Close window and OpenGL context

return 0;

}