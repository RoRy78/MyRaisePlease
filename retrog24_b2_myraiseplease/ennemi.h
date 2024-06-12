#ifndef ENNEMI_H
#define ENNEMI_H

#include "include.h"
#include "avatar.h"
#include "hero.h"
#include "obstacle.h"
#include "items.h"

enum etat{

    DEAD,
    ALIVE
};

enum ennemiHurtState {
    E_SAFE,
    E_HURTING,
    E_HURT
};

class Ennemi : public Avatar
{
protected:
    int itsID;
    int itsDamage;
    int itsHealth;
    etat itsEtat;
    int itsBadge;
    bool hasDropped = false;

    QElapsedTimer itsHurtTimer;
    ennemiHurtState hurt=E_SAFE;
    QRect * itsProjo = nullptr;
    dir itsProjoDirection;
    std::vector<Items *> * itsItemsList;

public:
    Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int aNbBadge = 10);

    virtual void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);
    virtual void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);
    virtual bool heroDetection(Hero* aHero);
    Items * dropItems();
    virtual void add_point(int x, int y);
    virtual void startItsHurtTimer();
    virtual qint64 itsTimeHurtElapsed();

    // getters
    etat getItsEtat();
    int getItsID();
    virtual int getItsBadge();
    virtual int getItsDirection();
    virtual bool IsAttacking();
    virtual QElapsedTimer getItsHurtTimer();
    virtual ennemiHurtState isHurt();
    virtual int getItsDetectionTimer();


    // setters
    virtual void setIsAttacking(bool attacking);
    virtual void setItsHurt(ennemiHurtState hurtState);
    virtual void setItsEtat();
    virtual QRect * getItsProjo();
    virtual void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);
    virtual bool isShooting();
};

#endif // ENNEMI_H
