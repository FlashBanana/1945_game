#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "Bullet.h"
#include "Enemies.h"
#include "Player.h"
#include "base_boss.h"
#include "Perks.h"
#include <string.h>
#include "engine/Utility.h"
#include "engine/VFX.h"

Rectangle get_enemy_collision(BaseEnemy* enemy);

Rectangle get_player_collision(Player* Player);

Rectangle get_bullet_collision(Bullet* bullet);

Rectangle get_bomb_collision(Bomb* bullet);

Rectangle get_perk_collision(perk* Perk);

void update_collisions(Player* Player, BulletPool* enemyBulletPool, BulletPool* PlayerBulletPool, Boss* boss, EnemyPool* enemyPool, PerkPool* perks, PerkPool* bossPerks);

#endif