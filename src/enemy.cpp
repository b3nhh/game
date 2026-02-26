#include "enemy.h"

Enemy::Enemy(RenderTexture *t)
:Entity(t)
{
    //setPosition((Vector2){40.0f,50.0f});
    disabled = false;
}
Enemy::Enemy()
{
    texture = nullptr;
    disabled = false;
}

void Enemy::Draw()
{
    if(!disabled)
        DrawTexture(texture->texture, 
        (int)(getX() - texture->texture.width*0.5f), 
        (int)(getY() - texture->texture.height*0.5f),
         RED);
    //DrawCircle(getX(), getY(), 20.0f, RED);
}


