#ifndef BOSS_H
#define BOSS_H

#include "include.h"
#include "ennemi.h"

enum typeOfAttack{
    cac,
    dist,
    none
};

class Boss : public Ennemi
{
private:
    int direction;
    bool isAttacking;
    bool IsShooting = false;
    QElapsedTimer attackCooldownTimer;
    std::vector<QPoint> chemin;
    int currentIndex;
    QElapsedTimer detectionTimer;
    QElapsedTimer detectionCooldownTimer;
    typeOfAttack itsAttack;

    int itsProjoDirection;
    dir itsDirection = UP;


public:
    Boss(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth, int nbBadge);
    void add_point(int x, int y);
    void setItsEtat();
    void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);
    void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);
    bool heroDetection(Hero* aHero);
    void setIsAttacking(bool attacking);
    bool IsAttacking();
    int getItsDirection();
    bool isShooting();
    typeOfAttack getItsAttack();
    void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);
    QRect* getItsProjo();
};

#endif // BOSS_H
