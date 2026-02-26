#include "gun.h"

Gun::Gun()
{
    bulletCount = 10;
    MaxBulletCount = 10;
    shootDelay = 0.9f;
    reloadDelay = 3.0f;
}

void Gun::Shoot(BulletManager *bM, Vector2 worldPos, Player *p, Timer *timer)
{
    if(bulletCount == 0) return;
    bM->SpawnBullet(worldPos,p);
    bulletCount--;
    StartTimer(timer, shootDelay);
    if(bulletCount == 0)
    {
        empty = true;
    }
}

void Gun::Reload(Timer *timer)
{
    reloading = true;
    StartTimer(timer, reloadDelay);
    bulletCount = MaxBulletCount;
    empty = false;
}
