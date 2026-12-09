#ifndef ENTITYSTATS_H
#define ENTITYSTATS_H

#include "raylib.h"

typedef struct
{
    Vector2 bulletDirection;
    int health;
    float speed;
    float shotSpeed;
    float damage;
}Stats;

#endif