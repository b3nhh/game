#pragma once
#include <raylib.h>

class Entity
{
    public:
    Entity();
    Entity(RenderTexture *t);
    void Move(float xValue, float yValue);//adds the given values to the current position to update the entitys place on screen
    float getX() {return position.x; };//return x
    float getY() {return position.y; };//return y
    float getAX(){return acceleration.x;};
    float getAY(){return acceleration.y;};
    void addPositionX(float addX) {position.x += addX;};
    void addPositionY(float addY) {position.y += addY;};
    void setPositionX(float newX) {position.x = newX;};
    void setPositionY(float newY) {position.y = newY;};
    void setAccelerationX(float newX){acceleration.x = newX;};
    void setAccelerationY(float newY){acceleration.y = newY;};
    Vector2 getPosition() { return position; };
    Vector2 getAcceleation() {return acceleration;};
    void setHealth(double d) {health = d;};
    void updateHealth(double h) {health += h;}; //updates the health by h to cause damage to entity
    double getHealth() {return health;};
    void setPosition(Vector2 newPosition) {position = newPosition;}; //sets the current position of entity to a vectur
    void setAcceleration(Vector2 newAcceleration) {acceleration = newAcceleration;};
    Rectangle getCollisionRect()//returns a rectangle to use for collision checking
    { return (Rectangle){(float)(position.x - texture->texture.width*0.5f), (float)(position.y - texture->texture.height*0.5f), (float)texture->texture.width,(float) texture->texture.height};};
    void changeDisable() {disabled = !disabled;};
    bool isDisabled() {return disabled;};
    void setDisableFalse() {disabled = false;};
    void setTexture(RenderTexture *t) {texture = t;};
protected:
    Vector2 position;
    Vector2 acceleration;
    RenderTexture *texture;
    double health;
    bool disabled;
};