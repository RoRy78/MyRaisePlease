#ifndef ENNEMI_H
#define ENNEMI_H
#include "avatar.h"
#include "hero.h"

class Hero;
class Ennemi : public Avatar
{
protected:
    int itsID;
    int itsDamage;
    int itsHealth;
public:
    Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth);
    
    virtual void attack(Hero* aHero);
    virtual void updatePosition(Hero *aHero);
    virtual bool heroDetection(Hero* aHero);
    virtual void dropItems();
    virtual void setIsAttacking(bool attacking);
    virtual bool IsAttacking();
    virtual int getItsDirection();
    virtual void add_point(int x, int y);
    
    void getHurt(int aDamage);
    
};

#endif // ENNEMI_H
