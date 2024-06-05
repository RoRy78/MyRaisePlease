#ifndef ENNEMI_H
#define ENNEMI_H
#include "avatar.h"
#include "hero.h"

class Hero;

enum etat{

    DEAD,
    ALIVE
};

class Ennemi : public Avatar
{
protected:
    int itsID;
    int itsDamage;
    int itsHealth;
    etat itsEtat;
public:
    Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth);
    etat getItsEtat();
    int getItsID();
    virtual void setItsEtat();
    virtual void attack(Hero* aHero);
    virtual void updatePosition(Hero *aHero);
    virtual bool heroDetection(Hero* aHero);
    virtual void dropItems();
    virtual void setIsAttacking(bool attacking);
    virtual bool IsAttacking();
    virtual int getItsDirection();
    virtual void add_point(int x, int y);
    
};

#endif // ENNEMI_H
