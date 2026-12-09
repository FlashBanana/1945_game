#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "Bullet.h"
#include "Enemies.h"
#include "Player.h"
#include "Perks.h"
#include <string.h>
#include "engine/Utility.h"
#include "engine/VFX.h"

Rectangle getEnemyCollision(base_enemy* enemy);

Rectangle getPlayerCollision(player* Player);

Rectangle getBulletCollision(Bullet* bullet);

Rectangle getBombCollision(Bomb* bullet);

Rectangle getPerkCollision(perk* Perk);

void update_collisions(player* Player, BulletPool* enemyBulletPool, BulletPool* PlayerBulletPool, EnemyPool* enemyPool, perkPool* perks);

#endif