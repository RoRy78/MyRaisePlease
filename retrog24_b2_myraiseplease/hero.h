#ifndef HERO_H
#define HERO_H

#include "items.h"
#include "avatar.h"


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



public:
    Hero();
    // void updatePosition();
    // void melee_attack(Cac * arme);
    // void distance_attack(Dist * arme);
    // void moveUp(bool enable);
    // void moveDown(bool enable);
    // void moveRight(bool enable);
    // void moveLeft(bool enable);
    // void setItsAnimation(bool animation);

    // int getItsXSpeed();
    // int getItsYSpeed();

    // void useConsommable();
    // void collect(Items * item);
    // void interact();
    // void buy();

};

#endif // HERO_H
