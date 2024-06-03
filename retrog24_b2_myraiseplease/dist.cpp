#include "dist.h"

Dist::Dist(float aSpeed, int aDamage):Armes(aDamage), itsSpeed(aSpeed) {}

float Dist::getItsSpeed()
{
    return itsSpeed;
}
