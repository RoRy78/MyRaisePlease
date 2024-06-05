#include "ennemi.h"

void Ennemi::attack(Hero* aHero)
{

}

void Ennemi::updatePosition(Hero *aHero)
{

}

bool Ennemi::heroDetection(Hero* aHero)
{

}

void Ennemi::dropItems()
{

}

void Ennemi::setIsAttacking(bool attacking)
{

}

bool Ennemi::IsAttacking()
{

}

int Ennemi::getItsDirection()
{

}

void Ennemi::add_point(int x, int y)
{

}

Ennemi::Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth) : Avatar(aAvatar,aSpeed,aHealth), itsDamage(damage), itsID(ID), itsEtat(ALIVE)
{

}

etat Ennemi::getItsEtat()
{
    return itsEtat;
}

int Ennemi::getItsID()
{
    return itsID;
}

void Ennemi::setItsEtat()
{

}

