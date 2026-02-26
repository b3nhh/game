#include "bullet.h"
#include <iostream>
Bullet::Bullet(RenderTexture *t)
:bulletTexture(t)
{
    disabled = true;
    color = BLACK;
}

Bullet::Bullet()
{
    bulletTexture = nullptr;
    disabled = true;
    color = BLACK;
}

bool Bullet::checkColision(Rectangle r)
{
    return CheckCollisionRecs(getCollisionRect(), r);
}

void Bullet::Draw()
{
    
    DrawTexture(bulletTexture->texture,
                (int)(position.x - bulletTexture->texture.width*0.5f),
                (int)(position.y - bulletTexture->texture.height*0.5f),
                color);
}
