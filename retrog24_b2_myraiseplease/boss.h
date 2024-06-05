#ifndef BOSS_H
#define BOSS_H

#include <ennemi.h>

class Boss : public Ennemi
{
private:
    int direction;
    bool isAttacking;
    QElapsedTimer attackCooldownTimer;
    std::vector<QPoint> chemin;
    int currentIndex;
    QElapsedTimer detectionTimer;

public:
    Boss(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth);
    void add_point(int x, int y);
    void setItsEtat();
    void attack(Hero* aHero);
    void updatePosition(Hero *aHero);
    bool heroDetection(Hero* aHero);
    void dropItems();
    void setIsAttacking(bool attacking);
    bool IsAttacking();
    int getItsDirection();
};

#endif // BOSS_H
