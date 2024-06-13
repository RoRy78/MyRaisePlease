#ifndef CAC_ENNEMI_H
#define CAC_ENNEMI_H

#include "include.h"
#include "ennemi.h"

class CaC_Ennemi : public Ennemi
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
    ennemiHurtState hurt=E_SAFE;

public:
    CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth , int nbBadge)  ;

    // définition des fonctions virtuelles
    void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);
    void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);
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
    void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);
    bool isShooting();

};

#endif // CAC_ENNEMI_H
