#pragma once
#include <raylib.h>
#include "bullet.h"

#include "enemyManager.h"
#include "player.h"
#include <vector>

using namespace std;
class Renderer;
inline int MAX_BULLETS = 4000000;

inline float bulletRadius = 10.0f;


class BulletManager
{
    public:
    BulletManager();
    // BulletManager(RenderTexture *b);
    void SpawnBullet(Vector2 worldPos, Player *p); //spawns bullets on screen
    void SetBulletTexture(RenderTexture *b);
    void UpdateBullet(); //updates the bullets current position basised on the acceleration of it 
    void DrawBullets();//draws all the active bullets on screen
    void handleInput(); //checks for all the inputs
    void checkBullets(); //checks if the player has maxed bullets idk what will happen tbh theres alot
    void CheckHitsEnemys(EnemyManager *e); //chekcs all the bullets against all the enemits en the enemy manager
    private:
    vector<Bullet> bullets; //array of bullets
    int bulletCount;    //current active bullets
    int disabledBullets;//number of disabled bullets
    float bulletSpeed;// the velocity of the bullet
    // Renderer *rendererPtr;
    // EnemyManager *enemyManagerPtr;
    // Player *playerPtr;
    // RenderTexture *bulletTexture;


};