#include "dist.h"

Dist::Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage, std::string aType):Armes(aName, aSprite, aDamage, aType), itsSpeed(aSpeed) {}

Dist::~Dist()
{
    delete itsMunitions;
}

float Dist::getItsSpeed()
{
    return itsSpeed;
}

Munitions * Dist::getItsAmmo()
{
    return itsMunitions;
}

void Dist::setItsAmmo(Munitions * aAmmo)
{
    itsMunitions = aAmmo;
}
