#ifndef DIST_ENNEMI_H
#define DIST_ENNEMI_H

#include "ennemi.h"
#include "hero.h"
#include <QElapsedTimer>
#include <vector>
#include <cmath>
#include <QPoint>
#include <QTimer>
#include <QObject>
#include <QWidget>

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
    Dist_Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth);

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

    // setters
    void setIsAttacking(bool attacking);
    void setItsHurt(ennemiHurtState hurtState);
    void setItsEtat();

private:
    void moveProjectile();
};

#endif // DIST_ENNEMI_H
