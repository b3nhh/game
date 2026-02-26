#pragma once
#include <raylib.h>
#include "player.h"
#include "enemyManager.h"
#include "bullet.h"
#include <vector>
#include "constants.h"
#include "renderer.h"
#include <cmath>
#include <iostream>
#include "bulletManager.h"
#include "gun.h"
#include "timer.h"
using namespace std;
// inline int MAX_BULLETS = 4000000;            

// inline float bulletRadius = 10.0f;

class Game
{
    public:
        Game(RenderTexture *bT, RenderTexture *pT, RenderTexture *eT);
        Game();
        ~Game();// cleans up all the textures hopefully
        void Draw();//draws all the game=(B8/(4*B13)) objects on screen
        
        void UpdateBullet(); //calls bulletmanager updatebullet method
       
        void handleInput(); //checks for all the inputs
        
        
        //probably will move all collision checks to a collision manager
        void UpdateEnemies();
        void CheckForHits();
        void CheckGameOver();
        bool IsGameOver() { return gameOver; };
        void DrawGameOver();
        void updateTimers();
        void CheckRoundOver();

    private:
        RenderTexture bulletTexture;    //texture of the bullet will be unloaded
        RenderTexture playerTexture;    //texture of the player will be unloaded
        RenderTexture enemyTexture;     //texture of the enemy will be unloaded
        Player player; 
        Gun gun;
        EnemyManager enemyManager;
        
        BulletManager bulletManager;
        Renderer renderer;
        Timer shootCoolDown;
        Timer reloadCoolDown;
        Timer playerIFrame;
        float playerIFrameTime;
        bool gameOver;
        bool roundOver;
};

