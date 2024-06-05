#ifndef CAC_ENNEMI_H
#define CAC_ENNEMI_H

#include "ennemi.h"
#include "hero.h"
#include <QElapsedTimer>
class CaC_Ennemi : public Ennemi
{
private:
    int direction;
    bool isAttacking;
    int currentIndex;
    QElapsedTimer attackTimer;
    vector<QPoint> chemin;
public:
    CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth)  ;
    void attack(Hero* aHero);
    void add_point(int x, int y);
    void updatePosition(Hero *aHero);
    bool heroDetection(Hero* aHero);
    void dropItems();
    void setIsAttacking(bool attacking);
    bool IsAttacking();
    int getItsDirection();


};
#endif // CAC_ENNEMI_H
