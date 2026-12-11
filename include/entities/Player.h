#ifndef PLAYER_H
#define PLAYER_H

#include "Bullet.h"
#include "globals.h"
#include "Bombs.h"
#include "engine/spriteRenderer.h"
#include "EntityStats.h"
#include "engine/Utility.h"

typedef struct
{
    int lives;
    int numBullets;
    int isInvulnerable;
    int isFlickering;
    Timer flickerTimer;
    Info playerStats;
    Sound PlaneSound;
    Sound supportPlaneSound;
}Player;

Player initialize_player(int lives,Info playerStats, Timer flickerTimer, Sound PlaneSound, Sound supportPlaneSound);

void draw_player(Player* player);

void update_player(Player* player,float deltaTime);

Vector2 get_turret_position(Player* player);

void get_damage(Player* Player, float damage);

void check_num_bullets(Player Player);

void lose_health_animation(Player* Player);

#endif