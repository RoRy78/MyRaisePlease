#ifndef DIST_ENNEMI_H
#define DIST_ENNEMI_H


#include "ennemi.h"
#include "hero.h"
#include "include.h"



class Dist_Ennemi : public Ennemi
{
private:
    int direction;
    bool isAttacking;

    std::vector<QPoint> chemin;
    int currentIndex;

    QElapsedTimer attackCooldownTimer;
    QElapsedTimer detectionTimer;
    QElapsedTimer detectionCooldownTimer;
    QElapsedTimer itsHurtTimer;

    ennemiHurtState hurt = E_SAFE;

    QRect *itsProjo = nullptr;
    int itsProjoDirection;

public:
    Dist_Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth , int nbBadge);

    // définition des fonctions virtuelles
    void updatePosition(Hero *aHero, std::list<Obstacle*> *someObstacles);
    void attack(Hero* aHero, std::list<Obstacle*> *someObstacles);
    bool heroDetection(Hero* aHero);
    void add_point(int x, int y);
    void startItsHurtTimer();
    qint64 itsTimeHurtElapsed();

    // getters
    int getItsDirection();
    bool IsAttacking();
    QElapsedTimer getItsHurtTimer();
    ennemiHurtState isHurt();
    int getItsDetectionTimer();
    QRect * getItsProjo();

    // setters
    void setIsAttacking(bool attacking);
    void setItsHurt(ennemiHurtState hurtState);
    void setItsEtat();
    void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);
    bool isShooting();

};

#endif // DIST_ENNEMI_H
