#ifndef CAC_H
#define CAC_H

#include "include.h"
#include "armes.h"

class CaC : public Armes
{
private:
    int itsRange;
public:
    CaC(std::string aName, QRect aSprite, int aRange, int aDamage, std::string aType = "CaCWeapon");
    int getItsRange();
};

#endif // CAC_H
