#include "Game.h"


#pragma region INITIALIZING GLOBALS
int lives = 3;
int screenWidth = 800;
int screenHeight = 450;
toShow_UI UI_shown = MAINMENU;
explosionSprite* explosionSprites = {0};
Vector2 screenScale = { 1.0f, 1.0f };
int numBombs = 3;
float deltaTime = 0.0f;
int difficultyLevel = 0;
float difficultyTimer = 0.0f;
int score = 0;
#pragma endregion

void restartGame(button_UI* button)
{
    Game* game = (Game*)button->gameData;
    Texture2D atlas = game->atlas;
    initializeGame((Game*)&button->gameData,atlas);
}

void initializeGame(Game* game,Texture2D atlas)
{   

    screenScale.x = (float)screenWidth / 640.0f;
    screenScale.y = (float)screenHeight / 480.0f;
    Texture2D atlasTXT = atlas;
    Sound bulletSounds[2] = {
        LoadSound("bin/resources/SFX/bullet_1.mp3"),
        LoadSound("bin/resources/SFX/bullet_2.mp3")
    };

    Sound planeSound = LoadSound("bin/resources/SFX/PlaneSound.mp3");
    Sound planeSound2 = LoadSound("bin/resources/SFX/PlaneSound2.mp3");
    Sound bombSound = LoadSound("bin/resources/SFX/bomb.mp3");

    sprite arrowSprite = {{0,0}, {568,384,8,23}};

    TraceLog(LOG_INFO,"ce %d", atlasTXT);
    #pragma region Instantiating explosions sprites
    sprite explosion1 = {
        .pos = {0,0},
        .sprite = {281,182,6,6}
    };

    sprite explosion2 = {
        .pos = {0,0},
        .sprite = {279,147,9,9}
    };

    sprite explosion3 = {
        .pos = {0,0},
        .sprite = {277,112,14,14}
    };

    sprite planeExplosion1 = {
        .pos = {0,0},
        .sprite = {9,309,50,50} // with 14 of offset on the X
    };
    sprite explosions[3] = 
    {
        explosion1,
        explosion2,
        explosion3
    };
    explosionSprites = initialize_explosions(explosions,3,planeExplosion1,7);
    #pragma endregion
    Vector2 position = { 0.0f, 0.0f };
    Rectangle frameRec = { 1.0f, 2.0f,35,35};
    Vector2 test_pos = {0.0f, 0.0f};
    //BULLETS
    Vector2 defaultBulletDirection = {0,-3};
    sprite defaultBulletFrame = {
        .pos = VectorZero,
        .sprite = {47,175,10,20},
        .scale = 1,
        .scaledRect = RectZero
    };

    sprite defaultBombFrame = {
        .pos = VectorZero,
        .sprite = {268,268,31,30},
        .scale = 2,
        .scaledRect = RectZero
    };

    //PLAYER
    Vector2 playerPosition = {GetScreenWidth()/2 - 16,GetScreenHeight()/2 - 16};
    Rectangle framePlayer = {5,400,62,63};
    sprite playerSprite = 
    {
        .pos = playerPosition,
        .sprite = framePlayer,
        .scaledRect = RectZero,
        .scale = 1.5f
    };
    
    BulletPool playerBulletPool = instantiate_bullet_pool(250,1,1,test_pos,atlas,defaultBulletFrame,defaultBulletDirection,bulletSounds,2);
    BombPool playerBombPool = instantiate_bomb_pool(6,3,999,test_pos,atlas,defaultBombFrame,defaultBulletDirection, bombSound);
    player simone = initialize_player(3,3,100,0.15f,1.0f,playerPosition,atlas,playerSprite,playerBulletPool,playerBombPool,defaultBulletDirection,planeSound,planeSound2);
    
    #pragma region Creating buttons
    // DEFAULT BUTTONS
    button_UI playGameButton = { 
        .button = {
            {
                (GetScreenWidth()/2) - 32,GetScreenHeight() / 3},
                {578,384,102,23},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = goToCharSelection,
            .gameData = game
        };
    button_UI quitGameButton = { 
        .button = {
            {
                (GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 120},
                {578,461,47,17},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = quitGame,
            .gameData = game
        };
    button_UI restartGameButton = {
        .button = {
            {
                (GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 60},
                {576,496,76,14},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = restartGame,
            .gameData = game
        };
    button_UI resumeButton = {
        .button = {
            {
                (GetScreenWidth()/2 - 32),(GetScreenHeight() / 3)},
                {576,480,67,14},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = resumeGame,
            .gameData = game
        };
    #pragma endregion

    #pragma region initializing mainMenu

    Rectangle menuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
    button_UI buttons[2] = {playGameButton, quitGameButton};
    mainMenu mainMenu = initialize_main_menu(atlas,menuSize,RectZero,buttons,2,arrowSprite);

    #pragma endregion

    #pragma region initializing pauseMenu
    Rectangle pauseMenuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
    button_UI pauseMenubuttons[3] = {resumeButton, quitGameButton, restartGameButton};
    pauseMenu pauseMenu = initialize_pause_menu(atlas, pauseMenuSize,RectZero,pauseMenubuttons,3,arrowSprite);
    #pragma endregion

    #pragma region initializing character selection menu

    Rectangle charSelMenuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
    button_UI character1 = {
        .button = {
                VectorZero,
                {5,400,62,62},
                .scaledRect = RectZero,
                .scale = 3
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = selectCharacter,
            .gameData = game
        };
    button_UI character2 = {
        .button = {
                VectorZero,
                {268,400,62,62},
                .scaledRect = RectZero,
                .scale = 3
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = selectCharacter,
            .gameData = game
        };
    button_UI characters[2] = { character1, character2 };
    characterSelectionMenu charSelMenu = initialize_character_menu(atlas, charSelMenuSize,RectZero,characters,2);

    #pragma endregion

    #pragma region initializing gameOver menu
    sprite gameOverSprite = {{(GetScreenWidth() / 2) - 49,100},{301,499,98,18}};
    button_UI gameOverButtons[3] = {playGameButton,quitGameButton,restartGameButton};
    gameOver gameOver = initialize_game_over(atlas, gameOverSprite,gameOverButtons,3,arrowSprite);
    #pragma endregion

    #pragma region initializing banner UI

    Rectangle borderRect = {1,GetScreenHeight() - 76,GetScreenWidth() - 1, 76};
    Rectangle innerRect = {2,GetScreenHeight() - 75,GetScreenWidth()-2, 75};
    sprite healthBorderRect = {{32,GetScreenHeight() - 30},{372,211,129, 13}};
    Rectangle healthInnerRect = {32,GetScreenHeight() - 40,300, 20};
    sprite lifeIcon = {{32,GetScreenHeight() - 70},{136,202,31,31}};
    sprite bannerIcon = {{GetScreenWidth() - 150,GetScreenHeight() - 65},{704,405,112,55}};
    sprite scoreSprite = {
        .pos = {350,GetScreenHeight() - 70},
        .sprite = {573,160,61,14},
        .scale = 2
    };
    sprite bombSprite = {
        .pos = {335,GetScreenHeight() - 40},
        .sprite = {268,268,31,30},
        .scale = 1.5f
    };
    sprite difficultySprite = {
        .pos = {10, 10},
        .sprite = {582,476,100,12},
        .scale = 1.2f
    };
    animation difficultyAnimation = {
        .frame = difficultySprite,
        .frameTime = 0.33f,
        .OGframeTime = 0.33f,
        .currentFrame = 0,
        .maxFrames = 2,
        .invertAnimation = 0,
        .playAnimation = NULL
    };
    gameScene banner = initialize_game_scene(atlas, borderRect,innerRect,healthBorderRect,healthInnerRect,bannerIcon,lifeIcon,bombSprite,scoreSprite,difficultySprite,difficultyAnimation,lives,simone.health);

    #pragma endregion

    #pragma region initializing UI
    
    UI userInterface = initialize_UI(atlas,mainMenu,pauseMenu,gameOver,banner,charSelMenu,arrowSprite);
    #pragma endregion

    #pragma region initializating map
    //MAP
    Vector2 positionmap = {0.0f,0.0f};
    Rectangle frameWater = {268.0f, 367.0f, 32,32};
    Rectangle frameIsland1 = {105.0f, 500.0f, 61,64};
    Rectangle frameIsland2 = {169.0f, 500.0f, 61,64};
    Rectangle frameIsland3 = {235.0f, 500.0f, 61,64};
    Rectangle frameMap[4] = {
        frameWater,
        frameIsland1,
        frameIsland2,
        frameIsland3
    };
    int sprites_count = (int)(sizeof(frameMap) / sizeof(frameMap[0]));
    MapPool map = initialize_map(GetScreenWidth(),GetScreenHeight(),atlas,frameMap,sprites_count,positionmap);
    #pragma endregion


    #pragma region ENEMY INITIALIZATION
    BulletPool enemyBulletPool = instantiate_bullet_pool(40,1,1,test_pos,atlas,defaultBulletFrame,test_pos,bulletSounds,4);
    BombPool enemyBombPool = instantiate_bomb_pool(6,3,999,test_pos,atlas,defaultBombFrame,defaultBulletDirection, bombSound);
    sprite enemy_sprite_0 = {
        .pos = {0,0},
        .sprite = {4,4,32,32},
        .scale = 1,
        .scaledRect = RectZero
    };
    sprite enemy_sprite_1 = {
        .pos = {0,0},
        .sprite = {4,37,32,32},
        .scale = 1,
        .scaledRect = RectZero
    };
    sprite enemy_sprite_2 = {
        .pos = {0,0},
        .sprite = {4,70,32,32},
        .scale = 1,
        .scaledRect = RectZero
    };
    sprite enemy_sprite_3 = {
        .pos = {0,0},
        .sprite = {4,103,32,32},
        .scale = 1,
        .scaledRect = RectZero
    };
    sprite enemy_sprite_4 = {
        .pos = {0,0},
        .sprite = {4,136,32,32},
        .scale = 1,
        .scaledRect = RectZero
    };
    sprite enemy_sprites[5] = {
        enemy_sprite_0,
        enemy_sprite_1,
        enemy_sprite_2,
        enemy_sprite_3,
        enemy_sprite_4
    };

    Vector2 playerRect = {simone.sprite_size.scaledRect.width,simone.sprite_size.scaledRect.height};

    #pragma region INITIALIZING PERKS
    sprite lifeUpSprite = {
        .pos = VectorZero,
        .sprite = {202,235,31,30},
        .scaledRect = RectZero,
        .scale = 1
    };
    
    perk lifeUp = {
        .active = 0,
        .perkSprite = lifeUpSprite,
        .pos = VectorZero,
        .type = LIFE,
        .anim = {
            .frame = lifeUpSprite,
            .frameTime = 0.33f,
            .OGframeTime = 0.33f,
            .currentFrame = 0,
            .maxFrames = 2,
            .invertAnimation = 0,
            .playAnimation = NULL
        }
    };

    sprite bulletsUpSprite = {
        .pos = VectorZero,
        .sprite = {235,235,31,30},
        .scaledRect = RectZero,
        .scale = 1
    };
    
    perk bulletsUp = {
        .active = 0,
        .perkSprite = bulletsUpSprite,
        .pos = VectorZero,
        .type = MOREBULLET,
        .anim = {
            .frame = bulletsUpSprite,
            .frameTime = 0.33f,
            .OGframeTime = 0.33f,
            .currentFrame = 0,
            .maxFrames = 2,
            .invertAnimation = 0,
            .playAnimation = NULL
        }
    }; 

    sprite bombRefillSprite = {
        .pos = VectorZero,
        .sprite = {268,268,31,30},
        .scaledRect = RectZero,
        .scale = 1
    };
    
    perk bombRefill = {
        .active = 0,
        .perkSprite = bombRefillSprite,
        .pos = VectorZero,
        .type = BOMBS,
        .anim = {
            .frame = bombRefillSprite,
            .frameTime = 0.33f,
            .OGframeTime = 0.33f,
            .currentFrame = 0,
            .maxFrames = 2,
            .invertAnimation = 1,
            .playAnimation = NULL
        }
    };

    perk availablePerks[3] = {
        lifeUp,
        bulletsUp,
        bombRefill
    };
    perkPool perks = initialize_perkPool(availablePerks,3,10,0.05f,atlas);

    #pragma endregion

    EnemyPool enemy = initialize_enemy(5,1,10,5,atlas,5,enemy_sprites,playerRect,enemyBulletPool,perks);
    #pragma endregion

    game->Player = simone;
    game->enemyPool = enemy;
    game->map = map;
    game->userInterface = userInterface;
    game->perks = perks;
    game->atlas = atlas;
}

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