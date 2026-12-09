#include "Player.h"

player initialize_player(double speed, int lives, float health, float shotSpeed, float bombSpeed, Vector2 position, Texture2D atlas, sprite sprite_size, BulletPool playerBulletPool, BombPool playerBombPool,Vector2 bulletDirection, Sound PlaneSound, Sound supportPlaneSound)
{
    Rectangle scaledSprite = getScaledRect(sprite_size.sprite,sprite_size.scale);
    sprite_size.scaledRect = scaledSprite;
    player new_player = 
    {
        .speed = speed,
        .lives = lives,
        .health = health,
        .maxHealth = health,
        .shotTimer = shotSpeed,
        .OGshotTimer = shotSpeed,
        .bombTimer = bombSpeed,
        .OGbombTimer = bombSpeed,
        .position = position,
        .atlas = atlas,
        .PlaneSound = PlaneSound,
        .supportPlaneSound = supportPlaneSound,
        .sprite_size = sprite_size,
        .numBullets = 1,
        .playerBulletPool = playerBulletPool,
        .playerBombPool = playerBombPool,
        .bulletDirection = bulletDirection,
        .isInvulnerable = 0,
        .isFlickering = 0,
        .flickerTimer = 0.0f,
        .invulnerabilityTimer = 0.0f
    };
    return new_player;
}

void draw_player(player* player)
{
    
    if(player->isFlickering == 0)
        DrawTexturePro(player->atlas,player->sprite_size.sprite,player->sprite_size.scaledRect,VectorZero,0,WHITE);
        //DrawTextureRec(player->sprite,player->sprite_size, player->position, WHITE);
}

void update_player(player* player,float deltaTime)
{
    if(player->isInvulnerable == 0)
    {
        if(!IsSoundPlaying(player->PlaneSound)) PlaySound(player->PlaneSound);
        if(!IsSoundPlaying(player->supportPlaneSound)) PlaySound(player->supportPlaneSound);
        //float w = player->sprite_size.sprite.width * player->sprite_size.scale;
        //float h = player->sprite_size.sprite.height * player->sprite_size.scale;
        if((IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) && player->position.x > 0)
        player->position.x -= player->speed;

        if((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) && player->position.x < GetScreenWidth() - player->sprite_size.scaledRect.width)
        player->position.x += player->speed;

        if((IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) && player->position.y > 0)
        player->position.y -= player->speed;

        if((IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) && player->position.y < GetScreenHeight() - player->sprite_size.scaledRect.height)
        player->position.y += player->speed;

        player->shotTimer -= deltaTime; 
        player->bombTimer -= deltaTime;

        if(IsKeyDown(KEY_Z) && player->shotTimer < 0)
        {
            
            PlaySound(player->playerBulletPool.bulletSounds[rand() % player->playerBulletPool.maxBulletSounds]);
            check_num_bullets(*player);
            player->shotTimer = player->OGshotTimer;
        }
        if(IsKeyDown(KEY_B) && player->bombTimer < 0)
        {
            PlaySound(player->playerBombPool.bombSound);
            spawn_bomb(&player->playerBombPool,GetTurretPosition(player),player->bulletDirection);
            player->bombTimer = player->OGbombTimer;
        }
        updateScaledSpritePos(&player->sprite_size,player->position);
    }
    else
    {
            
        player->invulnerabilityTimer += deltaTime;
        if(player->invulnerabilityTimer > 3.0f)
        {
            player->isInvulnerable = 0;
            player->isFlickering = 0;
            player->invulnerabilityTimer = 0.0f;
        }
        else
        {
            player->flickerTimer += deltaTime;
            if(player->flickerTimer > 0.5f)
            {
                player->isFlickering = player->isFlickering == 0 ? 1 : 0;
                player->flickerTimer = 0.0f;
            }
        }
    }
    
}

Vector2 GetTurretPosition(player* player)
{
    Vector2 turret_pos = {0,0};
    turret_pos.x = (player->position.x + player->sprite_size.scaledRect.width/2);
    turret_pos.y = player->position.y;
    return turret_pos;
}

void GetDamage(player* Player, float damage)
{
    Player->health -= damage;
    if(Player->health <= 0.0f)
    {
        lives -= 1;
        Player->health = Player->maxHealth;
        Player->isInvulnerable = 1;
    }
}

void check_num_bullets(player Player)
{
    if (Player.numBullets < 1)
    {
        spawn_bullet(&Player.playerBulletPool, GetTurretPosition(&Player), Player.bulletDirection);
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

        spawn_bullet(&Player.playerBulletPool, GetTurretPosition(&Player), bulletDirection);
    }
}

