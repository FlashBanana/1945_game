#include "Player.h"

Player initialize_player(int lives,Info playerStats, Timer flickerTimer, Sound PlaneSound, Sound supportPlaneSound)
{
    
    Rectangle scaledSprite = get_scaled_rect(playerStats.spriteInfo.sprite,playerStats.spriteInfo.scale);
    playerStats.spriteInfo.scaledRect = scaledSprite;
    
    Player new_player = 
    {
        .playerStats = playerStats,
        .flickerTimer = flickerTimer,
        .lives = lives,
        .PlaneSound = PlaneSound,
        .supportPlaneSound = supportPlaneSound,
        .numBullets = 1,
        .isInvulnerable = 0,
        .isFlickering = 0,
    };
    return new_player;
}

void draw_player(Player* player)
{
    
    if(player->isFlickering == 0)
        DrawTexturePro(player->playerStats.atlas,player->playerStats.spriteInfo.sprite,player->playerStats.spriteInfo.scaledRect,VectorZero,0,WHITE);
        //DrawTextureRec(player->sprite,player->sprite_size, player->position, WHITE);
}

void update_player(Player* player,float deltaTime)
{
    if(player->isInvulnerable == 0)
    {
        if(!IsSoundPlaying(player->PlaneSound)) PlaySound(player->PlaneSound);
        if(!IsSoundPlaying(player->supportPlaneSound)) PlaySound(player->supportPlaneSound);
        //float w = player->sprite_size.sprite.width * player->sprite_size.scale;
        //float h = player->sprite_size.sprite.height * player->sprite_size.scale;
        if((IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) && player->playerStats.position.x > 0)
        player->playerStats.position.x -= player->playerStats.speed;

        if((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) && player->playerStats.position.x < GetScreenWidth() - player->playerStats.spriteInfo.scaledRect.width)
        player->playerStats.position.x += player->playerStats.speed;

        if((IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) && player->playerStats.position.y > 0)
        player->playerStats.position.y -= player->playerStats.speed;

        if((IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) && player->playerStats.position.y < GetScreenHeight() - player->playerStats.spriteInfo.scaledRect.height)
        player->playerStats.position.y += player->playerStats.speed;

        player->playerStats.shotTimer.timerCheck -= deltaTime; 
        player->playerStats.bombTimer.timerCheck -= deltaTime;

        if(IsKeyDown(KEY_Z) && player->playerStats.shotTimer.timerCheck < 0)
        {
            
            PlaySound(player->playerStats.bulletPool.bulletSounds[rand() % player->playerStats.bulletPool.maxBulletSounds]);
            check_num_bullets(*player);
            player->playerStats.shotTimer.timerCheck = player->playerStats.shotTimer.timerDuration;
        }
        if(IsKeyDown(KEY_B) && player->playerStats.bombTimer.timerCheck < 0 && numBombs > 0)
        {
            PlaySound(player->playerStats.bombPool.bombSound);
            spawn_bomb(&player->playerStats.bombPool,get_turret_position(player),player->playerStats.bulletDirection,1);
            player->playerStats.bombTimer.timerCheck = player->playerStats.bombTimer.timerDuration;
        }
        update_scaled_sprite_pos(&player->playerStats.spriteInfo,player->playerStats.position);
    }
    else
    {
            
        player->playerStats.invulnerabilityTimer.timerCheck += deltaTime;
        if(player->playerStats.invulnerabilityTimer.timerCheck > player->playerStats.invulnerabilityTimer.timerDuration)
        {
            player->isInvulnerable = 0;
            player->isFlickering = 0;
            player->playerStats.invulnerabilityTimer.timerCheck = 0.0f;
        }
        else
        {
            player->flickerTimer.timerElapsed += deltaTime;
            if(player->flickerTimer.timerElapsed > player->flickerTimer.timerCheck)
            {
                player->isFlickering = player->isFlickering == 0 ? 1 : 0;
                player->flickerTimer.timerElapsed = 0.0f;
            }
        }
    }
    
}

Vector2 get_turret_position(Player* player)
{
    Vector2 turret_pos = {0,0};
    turret_pos.x = (player->playerStats.position.x + player->playerStats.spriteInfo.scaledRect.width/2);
    turret_pos.y = player->playerStats.position.y;
    return turret_pos;
}

void get_damage(Player* Player, float damage)
{
    Player->playerStats.health -= damage;
    if(Player->playerStats.health <= 0.0f)
    {
        lives -= 1;
        Player->playerStats.health = Player->playerStats.maxHealth;
        Player->isInvulnerable = 1;
        if(lives <= 0)
        {
            UI_shown = GAMEOVER;
        }
    }
}

void check_num_bullets(Player Player)
{
    if (Player.numBullets < 1)
    {
        spawn_bullet(&Player.playerStats.bulletPool, get_turret_position(&Player), Player.playerStats.bulletDirection);
        return;
    }

    float spreadStep = 0.5f; // distanza orizzontale tra un proiettile e il successivo
    float centerIndex = (Player.numBullets - 1) * 0.5f;

    for (int i = 0; i < Player.numBullets; i++)
    {
        float offset = (float)i - centerIndex;
        Vector2 bulletDirection = {
            .x = offset * spreadStep,
            .y = -3.0f
        };

        spawn_bullet(&Player.playerStats.bulletPool, get_turret_position(&Player), bulletDirection);
    }
}

