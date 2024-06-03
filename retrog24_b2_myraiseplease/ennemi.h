#ifndef ENNEMI_H
#define ENNEMI_H
#include "avatar.h"
class Ennemi : public Avatar
{
protected:
    int itsDamage;
    int itsMaxHealth;
    int itsHealth;
public:
    virtual void attack();
    virtual void updatePosition();
    virtual bool heroDetection();
    virtual void dropItems();
    Ennemi(int damage);
};

#endif // ENNEMI_H
