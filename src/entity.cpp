#include "entity.h"

Entity::Entity()
{
    texture = nullptr;
    position = (Vector2){(float)800/2,(float)800/2};
    disabled = true;
    health = 100.0;
}
Entity::Entity(RenderTexture *t)
:texture(t)
{
    position = (Vector2){(float)800/2,(float)800/2};
    disabled = true;
    health = (double)100.0;
}

void Entity::Move(float xValue, float yValue)
{
    position.x += xValue;
    position.y += yValue;
}
