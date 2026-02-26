#pragma once
#include<raylib.h>
#include<entity.h>
class Bullet
{
    public:
    Bullet(RenderTexture *t);
    Bullet();//default constructor of the bullet i dont know what will happen if this runs game will prob break
    bool isDisabled() { return disabled; };
    void SetDamage(double d){damage = d;};
    bool checkColision(Rectangle r);    // checks the collision of the bullet with another rectangle
    //may need to expand to other shapes and textures but idk how to do that maybe a template but 
    //i think it would need to be a specific template that only allowed the shapes that works with checkcollision
    //but idk if you can even do that
    void Draw();//draws the bullet on screen
    void setTexture(RenderTexture *t) {bulletTexture = t;};//changes the current tecture of the bullet
    Rectangle getCollisionRect()//returnes a rectangle around the bullet baised on where it is on screen fr collisiion
    { return (Rectangle){position.x, position.y, (float)bulletTexture->texture.width, (float)bulletTexture->texture.height};};
    Vector2 position;//current position of bullet (x,y)
    Vector2 acceleration;//where the bullet needs to go to 
    bool disabled;  //if disabled dont draw or pefore movement 
    Color color;
    RenderTexture *bulletTexture;   //pointer to the texture to draw on screen loaded in game
    double damage;

};