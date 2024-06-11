#ifndef HERO_H
#define HERO_H

#include "vector"
#include "list"
#include "QElapsedTimer"

#include "items.h"
#include "avatar.h"
#include "cac.h"
#include "dist.h"
#include "obstacle.h"
#include "ennemi.h"
#include "consommable.h"
#include "obstacle.h"
class Ennemi;

enum animation{
    IDLE,
    POS1,
    POS2
};

enum hurtState
{
    SAFE,
    HURTING,
    HURT
};

class Hero : public Avatar
{
private:
    int itsMaxHealth;

    int itsXSpeed;
    int itsYSpeed;

    bool itsRight;
    bool itsLeft;
    bool itsUp;
    bool itsDown;

    hurtState hurt=SAFE;
    QElapsedTimer itsTimer;
    QElapsedTimer itsAttackTimer;

    animation itsAnimation;
    dir itsDirection=DOWN;
    bool itsAttacking = false;

    CaC * itsCaCWeaponEquipped = nullptr;
    Dist * itsDistWeaponEquipped = nullptr;
    std::pair<Consommable *, int> * itsConsoEquipped = nullptr;

    vector<Armes *> itsArmes;
    vector<std::pair<Consommable *, int> *> itsConso;
    vector<Munitions *> itsAmmo;

    QRect * itsProjo = nullptr;
    dir itsProjoDirection;

public:
    Hero();
    ~Hero();

    void updatePosition(std::list<Obstacle *>* someObstacles, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * someItems);
    void isObstacleMoveable(std::list<Obstacle *>* someObstacles, Obstacle* obstacle);
    void updateProjoPosition(std::list<Obstacle *>* someObstacles, std::list<Ennemi*> * someEnnemies);

    void melee_attack(std::list<Ennemi*> * someEnnemies);
    void distance_attack();

    void moveUp(bool enable);
    void moveDown(bool enable);
    void moveRight(bool enable);
    void moveLeft(bool enable);
    void setItsAnimation(animation animation);

    int getItsXSpeed();
    int getItsYSpeed();
    dir getItsDirection();
    animation getItsAnimation();
    int getItsMaxHealth();
    hurtState isHurt();
    std::pair<Consommable *, int> * getItsConsoEquipped();

    QElapsedTimer getItsTimer();
    void startItsTimer();
    qint64 itsTimeElapsed();


    void setItsAttacking(bool isAttacking);

    QElapsedTimer getItsAttackTimer();
    qint64 itsAttackTimeElapsed();
    void invalidateItsAttackTimer();


    void setItsDirection(dir);
    void setItsHealth(int damage);
    void setItsHurt(hurtState hurtState);


    void useConsommable();
    void collect(std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * item);
    void interact();
    void buy();

    bool isAttacking();
    bool isShooting();
    int isChangingSalle();
    QRect * getItsProjo();

};

#endif // HERO_H
