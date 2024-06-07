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
    QElapsedTimer detectionCooldownTimer;
    typeOfAttack itsAttack;

    dir itsDirection = UP;


public:
    Boss(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * ItemsList);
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
};

#endif // BOSS_H
