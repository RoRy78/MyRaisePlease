#include "ennemi.h"

void Ennemi::attack()
{

}

void Ennemi::updatePosition()
{

}

bool Ennemi::heroDetection()
{

}

void Ennemi::dropItems()
{

}

Ennemi::Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth) : Avatar(aAvatar,aSpeed,aHealth), itsDamage(damage), itsID(ID)
{

}

void Ennemi::getHurt(int aDamage)
{
    itsHealth -= aDamage;
}
