#pragma once
#include<raylib.h>
#include "entity.h"

class Player :public Entity
{
     //inherets all methods of entity class but will have player specific functions that idk yet 
    public:
    Player(RenderTexture *t);
    Player();//deafult player will cause game to break maybe
    void drawPlayer();
    bool CanShoot() {return canShoot;};
    void SwitchCanShoot() {canShoot = !canShoot;};
    private:
    bool canShoot;

};