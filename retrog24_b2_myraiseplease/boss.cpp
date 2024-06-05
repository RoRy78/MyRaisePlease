#include "boss.h"



Boss::Boss(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth) : Ennemi( ID, damage, aAvatar, aSpeed, aHealth)
{

}

void Boss::add_point(int x, int y)
{

}

void Boss::setItsEtat()
{

}

void Boss::attack(Hero *aHero)
{

}

void Boss::updatePosition(Hero *aHero)
{

}

bool Boss::heroDetection(Hero *aHero)
{
    return true;
}

void Boss::dropItems()
{

}

void Boss::setIsAttacking(bool attacking)
{

}

bool Boss::IsAttacking()
{
    return true;
}

int Boss::getItsDirection()
{
    return 0;
}
