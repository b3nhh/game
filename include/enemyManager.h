#pragma once
#include <iostream>
#include <raylib.h>
#include<enemy.h>
#include <vector>
#include "constants.h"
#include "player.h"
#include <cmath>
#include <timer.h>
using namespace std;

inline int MAX_ENEMIES = 40;
class EnemyManager
{
    public:
    EnemyManager(RenderTexture *t);
    EnemyManager();
    void DrawEnemies(); //draws all enemies baised on if their disabled
    Enemy* getEnemyAtI(int i);
    int getEnemyCount() {return enemyCount;};
    void subECount() {enemyCount--;};
    void addDisableCount(){ disabledEnemyCount++;};
    void UpdateEnemyPathfinding(Player *p);
    void UpdateEnemy();
    void CheckCollisionPlayer(Player *p, Timer *t, float time);
    int getDisabled(){return disabledEnemyCount;};
    int getEInWave(){return enemysInWave;};
    void ResetWave();
    private:
    //Player *player;
    vector<Enemy> enemyVector;  //vector of enemies to spawn 
    RenderTexture *enemyTexture;    //pointer to the enemy texture that gets loaded but honstly isent used 
    int enemyCount; //count of the current enemies i just have it to max enemies rn;
    int disabledEnemyCount; //count of disabled enemies idk what its used for tho
    int enemysInWave;
    
    
};

/*
wave one enemies are easy then as waves increase we want to slightly increase the size and start to add variation
we also want to slowly increase the speed of the enemies, we also increase their damage a little

we could have 10 enemy types
first two are small one is the same size as current and next one is blue same size, 
next two are 


*/