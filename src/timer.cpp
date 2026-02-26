#include "timer.h"

void StartTimer(Timer *timer, float lifetime)
{
    if(timer != nullptr)
        timer->TimerLife = lifetime;
}

void UpdateTimer(Timer* timer)
{
    if(timer != nullptr && timer->TimerLife > 0)
    {
        timer->TimerLife -= GetFrameTime();
    }
}
bool TimerDone(Timer *timer)
{
    if(timer != nullptr)
        return timer->TimerLife <= 0;
    return false;
}