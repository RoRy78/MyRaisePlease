#include "cac.h"

CaC::CaC(std::string aName, QRect aSprite, int aRange, int aDamage, std::string aType):Armes(aName, aSprite, aDamage, aType), itsRange(aRange) {}

int CaC::getItsRange()
{
    return itsRange;
}
