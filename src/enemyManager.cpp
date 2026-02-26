#include "enemyManager.h"

EnemyManager::EnemyManager(RenderTexture *t)
:enemyTexture(t), enemyVector(MAX_ENEMIES), enemyCount(MAX_ENEMIES)
{
    for(auto &e: enemyVector)
    {
        e.setTexture(t);
        e.setPosition((Vector2){(float)GetRandomValue(20, WIDTH*2- 50), (float)GetRandomValue(20, HEIGHT*2 - 20)});
        e.SetSpeed(1.5f);
        e.setDamage(2.0f);
    }
    enemyCount = 20;
    enemysInWave = 20;
    disabledEnemyCount = 0;
}

EnemyManager::EnemyManager()
{
    enemyTexture = nullptr;
}

void EnemyManager::DrawEnemies()
{
    for(int i = 0; i < enemyCount; i++)
    {
        if(!enemyVector[i].isDisabled())
            enemyVector[i].Draw();
            //DrawRectangleRec(enemyVector[i].getCollisionRect(), MAGENTA);
            
            //DrawText(TextFormat("%d", i), enemyVector[i].getX() - 3, enemyVector[i].getY() - 5, 30, BLACK);
            //  DrawLine(enemyVector[i].getX(),enemyVector[i].getY(),enemyVector[i].getX() + 50, enemyVector[i].getY() + 50, BLACK);
    }
}

Enemy* EnemyManager::getEnemyAtI(int i)
{
    return &enemyVector[i];
}

void EnemyManager::UpdateEnemyPathfinding(Player *p)
{
    /*
        get vector from enemy to player
        then to arctan(y/x) to get degrees
        player - enemy
    */
   //gets x and y
   for(int i = 0; i < enemyCount; i++)
   {
    Vector2 directionVector = {(p->getX() - getEnemyAtI(i)->getX()),
                            (p->getY() - getEnemyAtI(i)->getY())};
    
    float directionRad = (float)std::atan2(directionVector.y,directionVector.x); 
    
    enemyVector[i].setAcceleration(  (Vector2){enemyVector[i].GetSpeed()*cosf(directionRad),
                                                enemyVector[i].GetSpeed()*sinf(directionRad)});
   }
}

void EnemyManager::UpdateEnemy()
{
    for(int i = 0; i < enemyCount; i++)
    {
        enemyVector[i].addPositionX(enemyVector[i].getAX());
        enemyVector[i].addPositionY(enemyVector[i].getAY());
    }
    // for(auto &e : enemyVector)
    // {
    //     e.addPositionX(e.getAX());
    //     e.addPositionY(e.getAY());
    // }
}

void EnemyManager::CheckCollisionPlayer(Player *p, Timer *t, float time)
{
    //to see if enemy is near player we take abs of enemy pos - player pos < 3maybe
    if(TimerDone(t))
    {
    for(int i = 0; i < enemyCount; i++)
    {
        if(!enemyVector[i].isDisabled())
        {
            float x = enemyVector[i].getX() - p->getX();
            float y = enemyVector[i].getY() - p->getY();
            x = pow(x, 2.0);
            y = pow(y, 2.0);
            double z = sqrt(x + y);
            if(z > 50) continue;
            if(CheckCollisionRecs(enemyVector[i].getCollisionRect(), p->getCollisionRect()))
        {
            StartTimer(t, time);
            //cout << "hit by: " << i << endl;
            p->updateHealth(-enemyVector[i].getDamage());
        } 
        }
        
    }
    }
    
}

void EnemyManager::ResetWave()
{
    for(auto &e: enemyVector)
    {
        
        e.setPosition((Vector2){(float)GetRandomValue(20, WIDTH*2- 50), (float)GetRandomValue(20, HEIGHT*2 - 20)});
        e.SetSpeed(2.0f);
        e.setDamage(6.0f);
        e.setDisableFalse();
    }
    enemyCount = 30;
    enemysInWave = 30;
    disabledEnemyCount = 0;
}
