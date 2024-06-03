#include "armes.h"

Armes::Armes(std::string aName, QRect aSprite, int aDamage):Items(aName, aSprite), itsDamage(aDamage) {}

int Armes::getItsDamage()
{
    return itsDamage;
}
