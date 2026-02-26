#include "bulletManager.h"
#include "renderer.h"
// BulletManager::BulletManager()
// {
//     rendererPtr = nullptr;
//     playerPtr = nullptr;
//     enemyManagerPtr = nullptr;
//     bulletTexture = nullptr;
// }

BulletManager::BulletManager()
: bullets(MAX_BULLETS)
{
    // for(Bullet &b: bullets)
    // {
    //     b.setTexture(bulletTexture);
    // }
    bulletCount = 0;
    disabledBullets = 0;
    bulletSpeed = 10.0f;
}
void BulletManager::SpawnBullet(Vector2 worldPos, Player *p)
{
    /*
        get vector from player to mouse position
        then to arctan(y/x)
    */
   //gets x and y
   Vector2 directionVector = worldPos;
   //r->ScreenToWorld(GetMousePosition());
   directionVector.x -= p->getX();
   directionVector.y -= p->getY();
    // Vector2 directionVector = {(GetMousePosition().x - player.getX()),
    //                         (GetMousePosition().y - player.getY())};
    
    float directionRad = (float)std::atan2(directionVector.y,directionVector.x); 
    bullets[bulletCount].position.x = p->getX();
    bullets[bulletCount].position.y = p->getY();
    bullets[bulletCount].acceleration = (Vector2){bulletSpeed*cosf(directionRad),
                                                bulletSpeed*sinf(directionRad)};
    bullets[bulletCount].disabled = false;
    //activates the current bullet and moves on to next one in vector
    bulletCount++;
}
void BulletManager::SetBulletTexture(RenderTexture *bPtr)
{
    for(Bullet &b: bullets)
    {
        b.setTexture(bPtr);
    }
}
void BulletManager::UpdateBullet()
{
    for(int i = 0; i < bulletCount; i++)
    {
        if(!bullets[i].disabled)
        {
            bullets[i].position.x += bullets[i].acceleration.x;
            bullets[i].position.y += bullets[i].acceleration.y;
            if(bullets[i].position.x < -bulletRadius*2 ||
                bullets[i].position.x >= WIDTH*2 + bulletRadius*2 ||
                bullets[i].position.y < -bulletRadius*2 ||
                bullets[i].position.y >= HEIGHT*2 + bulletRadius*2)
                {
                    bullets[i].disabled = true;
                    disabledBullets++;
                }
        }
    }
}
void BulletManager::DrawBullets()
{
    for(int i = 0; i < bulletCount; i++)
    {
        if(!bullets[i].disabled)
        {
            bullets[i].Draw();
        }
    }
}
void BulletManager::checkBullets()
{
    if(bulletCount >= MAX_BULLETS)
    {
        bulletCount = 0;
        disabledBullets = 0;
    }
}
void BulletManager::CheckHitsEnemys(EnemyManager *e)
{
    
    for(int i = 0; i < bulletCount; i++)
    {
        if(bullets[i].disabled) continue;

        for(int j = 0; j < e->getEnemyCount(); j++)
        {
            if(e->getEnemyAtI(j)->isDisabled()) continue;

            if(bullets[i].checkColision(e->getEnemyAtI(j)->getCollisionRect()))
        {
            e->getEnemyAtI(j)->changeDisable();
            bullets[i].disabled = true;
            disabledBullets++;
            e->addDisableCount();
            
            break;
        }
        }
        
    }
}