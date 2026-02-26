#pragma once
#include "bulletManager.h"

#include "player.h"
#include "timer.h"
class Gun
{
    public:
    Gun();
    void Shoot(BulletManager *bM, Vector2 worldPos, Player *p, Timer *timer);
    void DrawGun();
    void Reload(Timer* timer);
    bool isEmpty() {return empty;};
    int getBulletCount() {return bulletCount; };
    int getMaxBulletCount() { return MaxBulletCount;};
    bool isReloading(){return reloading;};
    void changeReloading(){reloading = !reloading;};
    void setReloadFalse() {reloading = false;};
    private:
    int bulletCount;
    int MaxBulletCount;
    bool empty;
    float shootDelay;
    float reloadDelay;
    bool reloading;
    

};