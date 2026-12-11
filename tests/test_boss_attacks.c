#define CLOVE_SUITE_NAME BossAttacksSuite
#include "clove-unit.h"
#include "base_boss.h"
#include <math.h>

CLOVE_TEST(fan_angle_first_and_last_on_even_burst)
{
    float firstAngle = calculate_fan_angle_deg(0, 3, 0);
    float lastAngle = calculate_fan_angle_deg(2, 3, 0);

    CLOVE_FLOAT_EQ(15.0f, firstAngle);
    CLOVE_FLOAT_EQ(165.0f, lastAngle);
}

CLOVE_TEST(fan_angle_shifts_on_odd_burst)
{
    float evenAngle = calculate_fan_angle_deg(0, 3, 0);
    float oddAngle = calculate_fan_angle_deg(0, 3, 1);

    CLOVE_IS_TRUE(oddAngle > evenAngle);
}

CLOVE_TEST(zigzag_wave_zero_at_start)
{
    float wave = calculate_zigzag_wave(0.0f);
    CLOVE_FLOAT_EQ(0.0f, wave);
}

CLOVE_TEST(aimed_velocity_points_toward_target_with_expected_speed)
{
    Vector2 muzzle = { 100.0f, 50.0f };
    Vector2 target = { 100.0f, 150.0f }; // dritto verso il basso (+100 su Y)
    Vector2 vel = calculate_aimed_velocity(muzzle, target, 3.0f);

    CLOVE_FLOAT_EQ(0.0f, vel.x);
    CLOVE_FLOAT_EQ(3.0f, vel.y);
}

CLOVE_TEST(boss_takes_non_lethal_damage)
{
    score = 0;
    Boss boss = {0};
    boss.active = 1;
    boss.score = 100;
    boss.bossInfo.health = 50;
    boss.bossInfo.maxHealth = 50;
    Sound dummySound = {0};
    Texture2D atlas = {0};
    perk dummyPerk1= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = MOREBULLET};
    perk dummyPerk2= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = LIFE};
    perk dummyPerk3= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = BOMBS};
    perk perks[3] = {dummyPerk1, dummyPerk2, dummyPerk3};
    PerkPool dummyPerks = initialize_perk_pool(perks,3,10,1.0f,atlas);
    
    boss.bossPerkPool = dummyPerks;
    boss.deathSound = dummySound;
    
    get_boss_damage(&boss, 15);

    CLOVE_INT_EQ(35, boss.bossInfo.health);
    CLOVE_INT_EQ(1, boss.active);
    CLOVE_INT_EQ(0, boss.isDying);
    CLOVE_INT_EQ(0, score);
}

CLOVE_TEST(boss_defeat_updates_state_and_score)
{
    score = 200;
    Boss boss = {0};
    boss.active = 1;
    boss.isDying = 0;
    boss.score = 150;
    boss.bossInfo.health = 10;
    boss.bossInfo.maxHealth = 50;
    Sound dummySound = {0};
    Texture2D atlas = {0};
    perk dummyPerk1= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = MOREBULLET};
    perk dummyPerk2= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = LIFE};
    perk dummyPerk3= {.active = 0, .anim = {0}, .perkSprite = {.pos = {0,0},.scale = 1,.sprite = {0,0,0,0}},.pos = {0,0},.type = BOMBS};
    perk perks[3] = {dummyPerk1, dummyPerk2, dummyPerk3};
    PerkPool dummyPerks = initialize_perk_pool(perks,3,10,1.0f,atlas);
    
    boss.bossPerkPool = dummyPerks;
    boss.deathSound = dummySound;

    get_boss_damage(&boss, 10);

    CLOVE_INT_EQ(0, boss.active);
    CLOVE_INT_EQ(1, boss.isDying);
    CLOVE_INT_EQ(350, score);
}

CLOVE_TEST(increase_boss_difficulty_scales_and_clamps_speed)
{
    difficultyLevel = 2;
    Boss boss = {0};
    boss.score = 100;
    boss.bossInfo.maxHealth = 50;
    boss.bossInfo.speed = 4.0f;

    increase_boss_difficulty(&boss);

    CLOVE_INT_EQ(65, boss.bossInfo.maxHealth);
    CLOVE_FLOAT_EQ(5.0f, boss.bossInfo.speed); // 4.0 * 1.3 = 5.2 -> clamped a 5.0
    CLOVE_INT_EQ(130, boss.score);
}