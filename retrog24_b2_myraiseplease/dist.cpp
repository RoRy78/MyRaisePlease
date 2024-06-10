#include "dist.h"

Dist::Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage, std::string aType):Armes(aName, aSprite, aDamage, aType), itsSpeed(aSpeed) {}

float Dist::getItsSpeed()
{
    return itsSpeed;
}
