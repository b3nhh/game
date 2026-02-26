#include "player.h"

Player::Player(RenderTexture *t)
:Entity(t)
{
    disabled = false;
    canShoot = true;
}

Player::Player()
{
    texture = nullptr;
    disabled = false;
}

void Player::drawPlayer()
{
    DrawTexture(texture->texture, 
        (int)(getX() - texture->texture.width*0.5f), 
        (int)(getY() - texture->texture.height*0.5f),
         GOLD);
   // DrawRectangleRec(getCollisionRect(), MAGENTA);
    //DrawCircle(getX(), getY(), 20.0f, BLACK);
}


