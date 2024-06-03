#include "cac.h"

CaC::CaC(std::string aName, QRect aSprite, int aRange, int aDamage):Armes(aName, aSprite, aDamage), itsRange(aRange) {}

int CaC::getItsRange()
{
    return itsRange;
}
