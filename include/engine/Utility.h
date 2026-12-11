#ifndef UTILITY_H
#define UTILITY_H

typedef struct 
{
    float timerDuration;
    float timerElapsed;
    float timerCheck;
}Timer;


float decimal_random(int min, int max);
void clamp_float(float* value, float min, float max);
void clamp_int(int* value, int min, int max);

#endif