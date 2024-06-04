#ifndef HERO_H
#define HERO_H

#include "list"

#include "items.h"
#include "avatar.h"
#include "cac.h"
#include "dist.h"
#include "obstacle.h"

enum dir{
    RIGHT,
    LEFT,
    UP,
    DOWN
};

class Hero : public Avatar
{
private:
    int itsMaxHealth;

    int itsXSpeed;
    int itsYSpeed;

    bool itsRight;
    bool itsLeft;
    bool itsUp;
    bool itsDown;
    bool itsAnimation;
    dir itsDirection=DOWN;

    vector<Armes *> itsArmes;
    vector<Items *> itsItems;


public:
    Hero();
    void updatePosition(std::list<Obstacle *>* someObstacles);
    void melee_attack(CaC * arme);
    void distance_attack(Dist * arme);

    void moveUp(bool enable);
    void moveDown(bool enable);
    void moveRight(bool enable);
    void moveLeft(bool enable);
    void setItsAnimation(bool animation);

    int getItsXSpeed();
    int getItsYSpeed();
    dir getItsDirection();


    void setItsDirection(dir);

    void useConsommable();
    void collect(Items * item);
    void interact();
    void buy();

};

#endif // HERO_H
