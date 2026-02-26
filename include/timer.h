#pragma once
#include <raylib.h>
typedef struct
{
    float TimerLife;
}Timer;

void StartTimer(Timer *timer, float lifetime);

void UpdateTimer(Timer* timer);

bool TimerDone(Timer *timer);