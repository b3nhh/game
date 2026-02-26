#include "game.h"

Game::Game(RenderTexture *bT, RenderTexture *pT, RenderTexture *eT)
:bulletManager(), player(pT), enemyManager(eT), renderer(&player), gun(), 
shootCoolDown({0}),reloadCoolDown({0}),playerIFrame({0})
{
    bulletManager.SetBulletTexture(bT);
    gameOver = false;
    roundOver = false;
    playerIFrameTime = 0.8f;
}

Game::Game()
    : bulletManager(), shootCoolDown({0})
// :bullets(MAX_BULLETS):
{
    bulletTexture = LoadRenderTexture(20,20);
    playerTexture = LoadRenderTexture(42, 42);
    enemyTexture = LoadRenderTexture(42, 42);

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
    
    player = Player(&playerTexture);
    enemyManager = EnemyManager(&enemyTexture);
   
    renderer = Renderer(&player);
    bulletManager.SetBulletTexture(&bulletTexture);
    gameOver = false;
    gun = Gun();
}

Game::~Game()
{
    //UnloadRenderTexture(bulletTexture);
    //UnloadRenderTexture(playerTexture);
    //UnloadRenderTexture(enemyTexture);
    //delete renderer;
}

void Game::Draw()
{
    
    renderer.RenderScreen(&enemyManager, &bulletManager);
    renderer.DrawHud(&gun, 
        (Vector3){(float)enemyManager.getEnemyCount(), (float)enemyManager.getDisabled(),(float) enemyManager.getEInWave()}, roundOver);
    
}


void Game::UpdateBullet()
{
    bulletManager.UpdateBullet();
}



void Game::handleInput()
{
    if(IsKeyDown(KEY_D))player.Move(2.0f,0.0f);
    if(IsKeyDown(KEY_A))player.Move(-2.0f,0.0f);
    if(IsKeyDown(KEY_W))player.Move(0.0f, -2.0f);
    if(IsKeyDown(KEY_S))player.Move(0.0f, 2.0f);
    if(TimerDone(&reloadCoolDown))
    {
        gun.setReloadFalse();
        if(IsKeyPressed(KEY_R))gun.Reload(&reloadCoolDown);
    }
    
    if(TimerDone(&shootCoolDown) && player.CanShoot() && !gun.isReloading())
    {
        if(IsKeyPressed(KEY_SPACE))gun.Shoot(&bulletManager,
             (renderer.ScreenToWorld(GetMousePosition())), &player, &shootCoolDown);
    }
    if(roundOver)
    {
        
        if(IsKeyPressed(KEY_N)){
            roundOver = false;
            enemyManager.ResetWave();}
    }
    
}

void Game::UpdateEnemies()
{
    enemyManager.UpdateEnemyPathfinding(&player);
    enemyManager.UpdateEnemy();
    enemyManager.CheckCollisionPlayer(&player, &playerIFrame, playerIFrameTime);
}

void Game::CheckForHits()
{
    bulletManager.checkBullets();
    bulletManager.CheckHitsEnemys(&enemyManager);
}

void Game::CheckGameOver()
{
    if(player.getHealth() <= 0)
    {
        gameOver = true;
    }
}

void Game::DrawGameOver()
{
    
    renderer.DrawGameOver();
}

void Game::updateTimers()
{
    UpdateTimer(&shootCoolDown);
    UpdateTimer(&reloadCoolDown);
    UpdateTimer(&playerIFrame);
}

void Game::CheckRoundOver()
{
    if(enemyManager.getEnemyCount() == enemyManager.getDisabled())
    {
        roundOver = true;
    }
}