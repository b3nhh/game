#include <raylib.h>
#include "game.h"
#include <iostream>

using namespace std;

const int FPS = 60;
/*

*/
int main()
{

    InitWindow(WIDTH, HEIGHT, "RUN");
    
    SetTargetFPS(FPS);

    RenderTexture bulletTexture = LoadRenderTexture(20,20);  //texture of the bullet will be unloaded
    RenderTexture playerTexture= LoadRenderTexture(42, 42);    //texture of the player will be unloaded
    RenderTexture enemyTexture= LoadRenderTexture(42, 42);  

    BeginTextureMode(playerTexture);
    DrawCircle(21,21, 20.0f, GOLD);
    DrawCircleLines(21,21,20.0f,BLACK);
    EndTextureMode();
    BeginTextureMode(enemyTexture);
    DrawCircle(21,21, 20.0f, RED);
    DrawCircleLines(21,21,21.0f,BLACK);
    EndTextureMode();

    BeginTextureMode(bulletTexture);
        DrawCircle(10,10,bulletRadius, BLACK);
    EndTextureMode();
    // Font font = LoadFontEx("font/Lato-Light.ttf", 64, 0, 0);
    //delared game in a scope so that it is destroyed and all textures are unloaded before the window is destroyed
    {
        
    Game game(&bulletTexture, &playerTexture, &enemyTexture);
    while(WindowShouldClose() == false)
    {

        game.handleInput();
        if(!game.IsGameOver())
        {
            game.UpdateBullet();
            game.UpdateEnemies();
            game.CheckGameOver();
        }
        
        BeginDrawing();
        ClearBackground(DARKBLUE);
        if(game.IsGameOver())
        {
            game.DrawGameOver();
        } else
        {
            game.Draw(); 
        }
        
         
        EndDrawing();
        game.updateTimers();
        game.CheckForHits();
        game.CheckRoundOver();
        
        //cout << GetMousePosition().x << endl;
    }
    }
    UnloadRenderTexture(bulletTexture);
    UnloadRenderTexture(playerTexture);
    UnloadRenderTexture(enemyTexture);
    CloseWindow();
    return 0;
}