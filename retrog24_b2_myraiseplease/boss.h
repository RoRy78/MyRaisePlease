#ifndef BOSS_H
#define BOSS_H

#include <ennemi.h>
#include <QDebug>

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
    QElapsedTimer attackCooldownTimer;
    std::vector<QPoint> chemin;
    int currentIndex;
    QElapsedTimer detectionTimer;
    typeOfAttack itsAttack;

    dir itsDirection = UP;
    QRect * itsProjo = nullptr;
    dir itsProjoDirection;

public:
    Boss(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth);
    void add_point(int x, int y);
    void setItsEtat();
    void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);
    void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);
    bool heroDetection(Hero* aHero);
    void dropItems();
    void setIsAttacking(bool attacking);
    bool IsAttacking();
    int getItsDirection();
    bool isShooting();
    typeOfAttack getItsAttack();
};

#endif // BOSS_H
