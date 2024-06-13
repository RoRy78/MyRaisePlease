#ifndef HERO_H
#define HERO_H

#include "include.h"
#include "avatar.h"
#include "cac.h"
#include "ennemi.h"
#include "dist.h"
#include "consommable.h"
#include "marchand.h"
#include "munitions.h"
#include "items.h"
#include "buff.h"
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

    int itsHeroBadge = 0;

    int itsXSpeed;
    int itsYSpeed;

    bool itsRight;
    bool itsLeft;
    bool itsUp;
    bool itsDown;
    std::map<std::string, std::string> DistAmmo;

    hurtState hurt=SAFE;
    QElapsedTimer itsTimer;
    QElapsedTimer itsAttackTimer;

    animation itsAnimation;
    dir itsDirection=DOWN;
    bool itsAttacking = false;

    bool closeToMerchant = false;

    CaC* itsCaCWeaponEquipped = nullptr;
    Dist* itsDistWeaponEquipped = nullptr;
    Consommable * itsConsoEquipped = nullptr;

    std::vector<Dist *> itsDistWeapons;
    std::vector<CaC *> itsCaCWeapons;
    std::vector<Consommable *> itsConso;
    std::vector<Munitions *> itsAmmo;

    QRect * itsProjo = nullptr;
    dir itsProjoDirection;

public:
    Hero();
    ~Hero();


    void updatePosition(std::list<Obstacle *>* someObstacles, std::vector<Items *> * someItems,  Marchand * aMarchand, bool salleState);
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
    int getItsHeroBadge();
    hurtState isHurt();
    Consommable * getItsConsoEquipped();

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
    void setItsHeroBadge(int amount);


    void useConsommable();
    void collect(Items * item);
    void interact();
    void buy();

    bool isAttacking();
    bool isShooting();
    int isChangingSalle();
    QRect * getItsProjo();
    dir getItsProjoDir();

    bool isCloseToMerchant();
    void setItsCloseToMerchant(bool enable);

    CaC * getItsCaCWeapon();
    Dist* getItsDistWeapon();
    CaC* getItsCacWeapon();

    std::vector<Dist *> getItsListOfDistWeapon();
    std::vector<CaC *>  getItsListOfCaCWeapons();

    void setItsCaCWeaponEquipped(CaC* cacWeapon);
    void setItsDistWeaponEquipped(Dist* distWeapon);
};

#endif // HERO_H
