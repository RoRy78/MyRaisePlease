#ifndef ENNEMI_H
#define ENNEMI_H
#include "avatar.h"
#include "hero.h"
class Ennemi : public Avatar
{
protected:
    int itsID;
    int itsDamage;
    int itsHealth;
public:
    virtual void attack(Hero* aHero);
    virtual void updatePosition(Hero *aHero);
    virtual bool heroDetection(Hero* aHero);
    virtual void dropItems();
    virtual void setIsAttacking(bool attacking);
    virtual bool IsAttacking();
    virtual int getItsDirection();
    Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth);
};

#endif // ENNEMI_H
