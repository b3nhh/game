#pragma once
#include<raylib.h>
#include "entity.h"

class Enemy :public Entity
{   
    //inherets all methods of entity class but will have enemy specific functions that idk yet 
    public:
        Enemy();// default constructor of enemy will mauybe cause game to break if loads
        Enemy(RenderTexture *t);
        void Draw();
        void SetSpeed(float s) {enemySpeed = s;};
        float GetSpeed() {return enemySpeed;};
        double getDamage(){return damage;};
        void setDamage(double d) {damage = d;};///
    private:
        float enemySpeed;
        double damage;
};