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
Timer bossSpawnTimer = {
    .timerCheck = 60.0f,
    .timerElapsed = 0.0f
};

Sound planeExplosionSFX = {0};
int quitRequested = 0;

#pragma endregion

void restart_game(button_UI* button)
{
    Game* game = (Game*)button->gameData;
    Texture2D atlas = game->atlas;   // copia PRIMA di rigenerare tutto

    free_game(game);

    lives = 3;
    score = 0;
    numBombs = 3;
    difficultyLevel = 0;
    difficultyTimer = 0.0f;

    initialize_game(game, atlas);
    UI_shown = CHARACTERSELECTION;
}

void initialize_game(Game* game,Texture2D atlas)
{   
    screenScale.x = (float)screenWidth / 640.0f;
    screenScale.y = (float)screenHeight / 480.0f;
    Sound bulletSounds[2] = {
        LoadSound("resources/SFX/bullet_1.mp3"),
        LoadSound("resources/SFX/bullet_2.mp3")
    };
    Sound planeSound = LoadSound("resources/SFX/PlaneSound.mp3");
    Sound planeSound2 = LoadSound("resources/SFX/PlaneSound2.mp3");
    Sound bombSound = LoadSound("resources/SFX/bomb.mp3");
    planeExplosionSFX = LoadSound("resources/SFX/planeExplosion.mp3");
    Sound bossDeathSFX = LoadSound("resources/SFX/bossDeath.mp3");

    sprite arrowSprite = {{0,-23}, {568,384,8,23}};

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

    #pragma region PLAYER INITIALIZATION
    BulletPool playerBulletPool = instantiate_bullet_pool(250,1,1,test_pos,atlas,defaultBulletFrame,defaultBulletDirection,bulletSounds,2);
    BombPool playerBombPool = instantiate_bomb_pool(6,3,999,test_pos,atlas,defaultBombFrame,defaultBulletDirection, bombSound);
    Vector2 playerPosition = {GetScreenWidth()/2 - 16,GetScreenHeight()/2 - 16};
    Rectangle framePlayer = {5,400,62,63};
    sprite playerSprite = 
    {
        .pos = playerPosition,
        .sprite = framePlayer,
        .scaledRect = RectZero,
        .scale = 1.0f
    };
    
    Info playerInfo = {
        .bombTimer = {
            .timerDuration = 1.0f,
        },
        .invulnerabilityTimer = {
            .timerDuration = 3.0f
        },
        .shotTimer = {
            .timerDuration = 0.15f
        },
        .bombPool = playerBombPool,
        .bulletPool = playerBulletPool,
        .position = playerPosition,
        .atlas = atlas,
        .spriteInfo = playerSprite,
        .damage = 1,
        .health = 100,
        .maxHealth = 100,
        .bulletDirection = {0,-2},
        .shotSpeed = 0,
        .speed = 4.0f
    };
    Timer flickerTimer = {
        .timerCheck = 0.33f,
        .timerElapsed = 0.0f
    };
    Player player = initialize_player(3,playerInfo,flickerTimer,planeSound,planeSound2);
    //initialize_player(3,3,100,0.15f,1.0f,playerPosition,atlas,playerSprite,playerBulletPool,playerBombPool,defaultBulletDirection,planeSound,planeSound2);
    #pragma endregion
    
    #pragma region Creating buttons
    // DEFAULT BUTTONS
    button_UI playGameButton = { 
        .button = {
            {
                (GetScreenWidth()/2) - 51,GetScreenHeight() / 2},
                {578,384,102,23},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = go_to_char_selection,
            .gameData = game
        };
    button_UI quitGameButton = { 
        .button = {
            {
                (GetScreenWidth()/2 - 22),(GetScreenHeight() / 3) + 120},
                {578,461,44,15},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = close_game,
            .gameData = game
        };
    button_UI restartGameButton = {
        .button = {
            {
                (GetScreenWidth()/2 - 32),(GetScreenHeight() / 3) + 60},
                {582,504,74,13},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = restart_game,
            .gameData = game
        };
    button_UI resumeButton = {
        .button = {
            {
                (GetScreenWidth()/2 - 32),(GetScreenHeight() / 3)},
                {582,518,64,13},
                .scaledRect = RectZero,
                .scale = 1
            },
            .btnState = 0,
            .buttonHover = NULL,
            .buttonSelect = resume_game,
            .gameData = game
        };
    #pragma endregion

    #pragma region initializing mainMenu
    sprite bannerIcon = {
        .pos = {(screenWidth / 2) - 180,20},
        .sprite = {704,405,112,55},
        .scale = 3
    };


    Rectangle menuSize = {0,0,GetScreenWidth(),GetScreenHeight()};
    button_UI buttons[2] = {playGameButton, quitGameButton};
    mainMenu mainMenu = initialize_main_menu(atlas,menuSize,RectZero,buttons,2,arrowSprite,bannerIcon);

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
            .buttonSelect = select_character,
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
            .buttonSelect = select_character,
            .gameData = game
        };
    button_UI characters[2] = { character1, character2 };
    characterSelectionMenu charSelMenu = initialize_character_menu(atlas, charSelMenuSize,RectZero,characters,2);

    #pragma endregion

    #pragma region initializing gameOver menu
    sprite scoreSprite = {
        .pos = {275,125},
        .sprite = {573,160,61,14},
        .scale = 2
    };
    sprite gameOverSprite = {{(GetScreenWidth() / 2) - 49,100},{301,499,98,18}};
    button_UI gameOverButtons[2] = {quitGameButton,restartGameButton};
    gameOver gameOver = initialize_game_over(atlas, gameOverSprite,scoreSprite,gameOverButtons,2,arrowSprite);
    #pragma endregion

    #pragma region initializing banner UI
    bannerIcon.pos = (Vector2){screenWidth - 150,screenHeight - 65};
    bannerIcon.scale = 1;
    Rectangle borderRect = {1,GetScreenHeight() - 76,GetScreenWidth() - 1, 76};
    Rectangle innerRect = {2,GetScreenHeight() - 75,GetScreenWidth()-2, 75};
    sprite healthBorderRect = {{32,GetScreenHeight() - 30},{372,211,129, 13}};
    Rectangle healthInnerRect = {32,GetScreenHeight() - 40,300, 20};
    sprite lifeIcon = {{32,GetScreenHeight() - 70},{136,202,31,31}};
    scoreSprite.pos = (Vector2){350,GetScreenHeight() - 70};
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
    gameScene banner = initialize_game_scene(atlas, borderRect,innerRect,healthBorderRect,healthInnerRect,bannerIcon,lifeIcon,bombSprite,scoreSprite,difficultySprite,difficultyAnimation,lives,player.playerStats.health);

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

    Vector2 playerRect = {player.playerStats.spriteInfo.scaledRect.width,player.playerStats.spriteInfo.scaledRect.height};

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
    PerkPool perks = initialize_perk_pool(availablePerks,3,10,0.05f,atlas);

    #pragma endregion

    Info enemyInfo = {
        .shotTimer = {
            .timerDuration = 1.0f,
            .timerCheck = 1.0f
        },
        .bombPool = enemyBombPool,
        .bulletPool = enemyBulletPool,
        .position = VectorZero,
        .atlas = atlas,
        .multiSpriteInfo = malloc(5 * sizeof(sprite)),
        .maxSprites = 5,
        .damage = 1,
        .health = 5,
        .bulletDirection = {0,3},
        .shotSpeed = 60.0f,
        .speed = 2.0f
    };
    Timer explosionTimer = {
        .timerCheck = 0.025f,
        .timerElapsed = 0.0f,
        .timerDuration = 0.025f * explosionSprites->maxSprites
    };
    EnemyPool enemyPool = initialize_enemy(enemyInfo,explosionTimer,enemy_sprites,0.25f, 10, 6, 5, playerRect, perks);

    #pragma endregion

    #pragma region BOSS INITIALIZATION

    sprite bossSprite = {
        .pos = {0,0},
        .sprite = {795,3,100,100},
        .scale = 1,
        .scaledRect = RectZero
    };
    defaultBombFrame.scale = 1.5f;
    BulletPool bossBulletPool = instantiate_bullet_pool(200,1,1,test_pos,atlas,defaultBulletFrame,test_pos,bulletSounds,2);
    BombPool bossBombPool = instantiate_bomb_pool(30,3,999,test_pos,atlas,defaultBombFrame,defaultBulletDirection, bombSound);
    Info bossInfo = {
        .shotTimer = {
            .timerDuration = 1.0f,
            .timerCheck = 1.0f
        },
        .bombPool = bossBombPool,
        .bulletPool = bossBulletPool,
        .position = VectorZero,
        .atlas = atlas,
        .spriteInfo = bossSprite,
        .maxSprites = 0,
        .damage = 1,
        .health = 50,
        .maxHealth = 50,
        .bulletDirection = {0,3},
        .shotSpeed = 60.0f,
        .speed = 0.5f
    };
    Timer changeDirectionTimer = {
        .timerCheck = 2.5f,
        .timerDuration = 0.0f,
        .timerElapsed = 0.0f
    };
    

    Attacks attacks[4] = {
    { .type = FAN,     .num_bullets = 3, .duration = 4.0f, .shotSpeed = { .timerDuration = 0.9f  } },
    { .type = ZIGZAG,                    .duration = 5.0f, .shotSpeed = { .timerDuration = 0.12f } },
    { .type = CLOSING,                   .duration = 5.0f, .shotSpeed = { .timerDuration = 0.1f  } },
    { .type = AIMED, .duration = 4.0f, .shotSpeed = { .timerDuration = 0.1f } }
    };
    Timer AttackTimer = { .timerDuration = 2.0f, .timerCheck = 2.0f };
    PerkPool bossPerks = initialize_perk_pool(availablePerks,3,10,1.01f,atlas);
    Boss boss = initialize_boss(100,4,bossInfo,bossDeathSFX,bossPerks,attacks,AttackTimer,changeDirectionTimer);

    #pragma endregion

    game->Player = player;
    game->enemyPool = enemyPool;
    game->map = map;
    game->userInterface = userInterface;
    game->perks = perks;
    game->boss = boss;
    game->atlas = atlas;
}

void free_game(Game* game)
{
    if (game == NULL) return;

    // suoni (gli handle sono condivisi: si scaricano una volta sola)
    for (int i = 0; i < game->Player.playerStats.bulletPool.maxBulletSounds; i++)
        UnloadSound(game->Player.playerStats.bulletPool.bulletSounds[i]);
    UnloadSound(game->Player.PlaneSound);
    UnloadSound(game->Player.supportPlaneSound);
    UnloadSound(game->Player.playerStats.bombPool.bombSound);
    UnloadSound(planeExplosionSFX);
    planeExplosionSFX = (Sound){0};
    game->Player.PlaneSound = (Sound){0};
    game->Player.supportPlaneSound = (Sound){0};
    game->Player.playerStats.bombPool.bombSound = (Sound){0};

    free_bullet_pool(&game->Player.playerStats.bulletPool);
    free_bomb_pool(&game->Player.playerStats.bombPool);

    free_enemy_pool(&game->enemyPool);
    free_boss(&game->boss);
    free_map(&game->map);
    free_UI(&game->userInterface);

    free_explosions(explosionSprites);
    explosionSprites = NULL;
}

void close_game(button_UI* button)
{
    (void)button;
    quitRequested = 1;
}