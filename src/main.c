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

        if(IsKeyDown(KEY_P)) UI_shown = PAUSE;

        if (IsKeyPressed(KEY_RIGHT)) framesSpeed++;

        else if (IsKeyPressed(KEY_LEFT)) framesSpeed--;

        if (framesSpeed > MAX_FRAME_SPEED) framesSpeed = MAX_FRAME_SPEED;

        else if (framesSpeed < MIN_FRAME_SPEED) framesSpeed = MIN_FRAME_SPEED;

        // Draw
        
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

}

UnloadTexture(atlas); // Texture unloading

CloseWindow(); // Close window and OpenGL context

return 0;

}