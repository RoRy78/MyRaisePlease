#ifndef ENNEMI_H
#define ENNEMI_H
#include "avatar.h"
class Ennemi : public Avatar
{
protected:
    int itsID;
    int itsDamage;
    int itsHealth;
public:
    virtual void attack();
    virtual void updatePosition();
    virtual bool heroDetection();
    virtual void dropItems();
    Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth);
};

#endif // ENNEMI_H
