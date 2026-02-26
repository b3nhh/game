#include "renderer.h"
#include "constants.h"
using namespace std;

Renderer::Renderer(Player *p)
:playerPtr(p), font(LoadFontEx("font/Lato-Bold.ttf", 64, 0, 0)),tileRows(15*2), tileCols(23*2), backgroundMap(tileRows, vector<int>(tileCols, 0))
{
    
    for(int i = 0; i < 4; i++)
    {
        string grassFileName = "images/grass" + to_string(i+1) + ".png";
        Image grassImage = LoadImage(grassFileName.c_str());
        int newWidth = static_cast<int>((grassImage.width / 10) * scaleSize);
        int newHeight = static_cast<int>((grassImage.height / 10) * scaleSize);
        ImageResizeNN(&grassImage, newWidth, newHeight);
        grassTilesTextures.push_back(LoadTextureFromImage(grassImage));
    }
    
    InitTileMap(backgroundMap);
    camera = {0};
    camera.target = playerPtr->getPosition();
    camera.offset = (Vector2){WIDTH/2.0f, HEIGHT/2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

Renderer::~Renderer()
{
    for(int i = 0; i < grassTilesTextures.size(); i++)
    {
        UnloadTexture(grassTilesTextures[i]);
    }
    UnloadFont(font);
}

Renderer::Renderer()
:font(LoadFontEx("font/Lato-Light.ttf", 64, 0, 0)),tileRows(15*2), tileCols(23*2), backgroundMap(tileRows, vector<int>(tileCols, 0))
{
    
    for(int i = 0; i < 4; i++)
    {
        string grassFileName = "images/grass" + to_string(i+1) + ".png";
        Image grassImage = LoadImage(grassFileName.c_str());
        int newWidth = static_cast<int>((grassImage.width / 10) * scaleSize);
        int newHeight = static_cast<int>((grassImage.height / 10) * scaleSize);
        ImageResizeNN(&grassImage, newWidth, newHeight);
        grassTilesTextures.push_back(LoadTextureFromImage(grassImage));
    }
    
    InitTileMap(backgroundMap);

}

// Renderer::Renderer()
// {
//     playerPtr = nullptr;
// }

void Renderer::RenderScreen(EnemyManager *e, BulletManager *b)
{
    camera.target = playerPtr->getPosition();
    BeginMode2D(camera);
    //first render the background like grass 
    //then render floor loot when i add that
    //then render player and enemies
    //cout << e->getEnemyCount() << endl;
        for(int i = 0; i < tileRows; i++)
        {
            for(int j = 0; j < tileCols; j++)
            {
                
                switch (backgroundMap[i][j])
                {
                case 1:
                    DrawTexture(grassTilesTextures[0], (j*grassTilesTextures[0].width),
                                        (i* grassTilesTextures[0].height), WHITE);
                    break;
                case 2:
                    DrawTexture(grassTilesTextures[1], (j*grassTilesTextures[1].width),
                                        (i* grassTilesTextures[1].height), WHITE);
                    break;
                case 3:
                    DrawTexture(grassTilesTextures[2], (j*grassTilesTextures[2].width),
                                        (i* grassTilesTextures[2].height), WHITE);
                    break;
                case 4:
                    DrawTexture(grassTilesTextures[3], (j*grassTilesTextures[3].width),
                                        (i* grassTilesTextures[3].height), WHITE);
                    break;
                
                default:
                    cout << "default" << endl;
                    break;
                }
            }
        

    }
    playerPtr->drawPlayer();
    e->DrawEnemies();
    b->DrawBullets();
    DrawLine(playerPtr->getX(),playerPtr->getY(),GetScreenToWorld2D(GetMousePosition(), camera).x, GetScreenToWorld2D(GetMousePosition(), camera).y , BLACK);
    EndMode2D();
    // cout << "Getting health";
    // cout << playerPtr->getHealth() << endl;
    //  DrawText(TextFormat("Score: %f", 2.0), 200, 80, 43, RED);
    // DrawTextEx(font, to_string(playerPtr->getHealth()).c_str(), (Vector2){30,30}, 36.0f, 2.0f, LIGHTGRAY);
    // string currentAmmow = to_string(currB) + "/" + to_string(maxB);
    // DrawTextEx(font, currentAmmow.c_str(),  (Vector2){30,90}, 36.0f, 2.0f, MAROON);
}

void Renderer::InitTileMap(vector<vector<int>> &b)

{
    
    for(int i = 0; i < tileRows; i++)
    {
        for(int j = 0; j < tileCols; j++)
        {
            int r = GetRandomValue(1, 4);
            switch (r)
            {
            case 1:
                b[i][j] = 1;
                break;
            case 2:
                b[i][j] = 2;
                break;
            case 3:
                b[i][j] = 3;
                break;
            case 4:
                b[i][j] = 3;
                break;
            
            default:
                break;
            }
        }
    }
}

void Renderer::printBMap()
{
    for(int i = 0; i < tileRows; i++){
        for(int j = 0; j < tileCols; j++)
        {
            cout << backgroundMap[i][j] << " ";
        }
        cout << endl;
    }
}

void Renderer::DrawGameOver()
{
    camera.target = playerPtr->getPosition();
    BeginMode2D(camera);
    DrawText("GAME OVER!", playerPtr->getPosition().x, playerPtr->getPosition().y,  60, RED);
}

void Renderer::DrawHud(Gun *g, Vector3 enemyInfo, bool roundOver)
{
    DrawTextEx(font, to_string(static_cast<int>(playerPtr->getHealth())).c_str(), (Vector2){30,30}, 36.0f, 2.0f, LIGHTGRAY);
    string enemiesLeft = "Enemies Left:" + to_string((int)(enemyInfo.x-enemyInfo.y)) + "/" + to_string((int)(enemyInfo.z));
    DrawTextEx(font, enemiesLeft.c_str(),  (Vector2){WIDTH-300,30}, 36.0f, 2.0f, MAROON);
    if(g->isReloading())
    {
        DrawTextEx(font, "Reloading...",  (Vector2){30,90}, 36.0f, 2.0f, MAROON);
    }
    else
    {
        string currentAmmow = to_string(g->getBulletCount()) + "/" + to_string(g->getMaxBulletCount());
        DrawTextEx(font, currentAmmow.c_str(),  (Vector2){30,90}, 36.0f, 2.0f, MAROON);
    }
    if(roundOver)
    {
        DrawTextEx(font, "Round over N to start next wave!",  (Vector2){WIDTH/2-100,30}, 32.0f, 1.0f, MAROON);
    }
}
