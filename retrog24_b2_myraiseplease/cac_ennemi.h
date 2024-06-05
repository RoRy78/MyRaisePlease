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

    QElapsedTimer itsHurtTimer;
    ennemiHurtState hurt=E_SAFE;

public:
    CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth)  ;
    void add_point(int x, int y);
    void setItsEtat();
    void attack(Hero* aHero);
    void updatePosition(Hero *aHero);
    bool heroDetection(Hero* aHero);
    void dropItems();
    void setIsAttacking(bool attacking);
    bool IsAttacking();
    int getItsDirection();

    ennemiHurtState isHurt();
    QElapsedTimer getItsHurtTimer();
    void startItsHurtTimer();
    qint64 itsTimeHurtElapsed();

    void setItsHurt(ennemiHurtState hurtState);


};
#endif // CAC_ENNEMI_H
