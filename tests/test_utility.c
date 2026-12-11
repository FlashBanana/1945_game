#define CLOVE_SUITE_NAME UtilitySuite
#include "clove-unit.h"
#include "engine/Utility.h"
#include <stdlib.h>

CLOVE_TEST(clamp_int_inside_range)
{
    int testValue = 4;
    clamp_int(&testValue, 0, 7);
    CLOVE_INT_EQ(4, testValue);
}

CLOVE_TEST(clamp_int_above_max)
{
    int testValue = 12;
    clamp_int(&testValue, 0, 7);
    CLOVE_INT_EQ(7, testValue);
}

CLOVE_TEST(clamp_int_below_min)
{
    int testValue = -3;
    clamp_int(&testValue, 0, 7);
    CLOVE_INT_EQ(0, testValue);
}

CLOVE_TEST(clamp_float_below_min)
{
    float testValue = -2.5f;
    clamp_float(&testValue, 0.0f, 10.0f);
    CLOVE_FLOAT_EQ(0.0f, testValue);
}

CLOVE_TEST(decimal_random_within_bounds)
{
    srand(12345);
    for (int i = 0; i < 100; i++)
    {
        float randomResult = decimal_random(0.0f, 1.0f);
        CLOVE_IS_TRUE(randomResult >= 0.0f && randomResult <= 1.0f);
    }
}