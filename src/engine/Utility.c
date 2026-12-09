#include "engine/Utility.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

float decimal_random(int min, int max)
{
    if(min > max)
    {
        printf("Min higher than max | File: %s, Function: %s, Line: %i", __FILE__, __FUNCTION__, __LINE__);
        return 0.0f;
    } 
    if(min == 0 && max == 0)
    {
        printf("Both Min and Max are set to 0 | File: %s, Function: %s, Line: %i", __FILE__, __FUNCTION__, __LINE__);
        return 0.0f;
    }
    float result = ((float)rand()/(float)(RAND_MAX)) * max;
    result += min;
    printf("%f\n", result);
    return result;
}

void clampfloat(float* value, float min, float max)
{
    if(*value < min) *value = min;
    if(*value > max) *value = max;
}

void clampInt(int* value, int min, int max)
{
    if(*value < min) *value = min;
    if(*value > max) *value = max;
}