#ifndef CAC_ENNEMI_H
#define CAC_ENNEMI_H

#include "ennemi.h"
#include "hero.h"
#include <QElapsedTimer>
#include <vector>
#include <cmath>
#include <QPoint>
#include <QTimer>
#include <QObject>
#include <QWidget>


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
    CaC_Ennemi(int ID,int damage, float aSpeed, int aHealth, QRect aAvatar, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * itsItemsList)  ;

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

};
#endif // CAC_ENNEMI_H
