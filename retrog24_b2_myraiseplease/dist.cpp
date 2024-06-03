#include "dist.h"

Dist::Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage):Armes(aName, aSprite, aDamage), itsSpeed(aSpeed) {}

float Dist::getItsSpeed()
{
    return itsSpeed;
}
