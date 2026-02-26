#pragma once
#include <raylib.h>
#include "player.h"
#include <vector>
#include <string>
#include <iostream>
#include "enemyManager.h"
#include "bulletManager.h"
#include "gun.h"

using namespace std;
inline int grassTextures = 4;
inline int scaleSize = 2; //scaled up the 32x32 pixles to 64x64
class Renderer
{
    public:
    Renderer(Player *p);
    ~Renderer();
    Renderer();
    
    void RenderScreen(EnemyManager *e, BulletManager *b);
    void InitTileMap(vector<vector<int>> &b);
    void printBMap();
    Vector2 ScreenToWorld(Vector2 screenV){return GetScreenToWorld2D(screenV, camera);};
    void DrawGameOver();
    void DrawHud(Gun *g,Vector3 enemyInfo, bool roundOver);
    private:
    vector<Texture2D> grassTilesTextures;
    int tileRows;
    int tileCols;
    Player* playerPtr; //used for drawing player at center of screen an calsulating values
    
    vector<vector<int>> backgroundMap;
    Font font;
    Camera2D camera;
    


};