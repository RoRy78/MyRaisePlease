#include "cac.h"

CaC::CaC(int aRange, int aDamage):Armes(aDamage), itsRange(aRange) {}

int CaC::getItsRange()
{
    return itsRange;
}
