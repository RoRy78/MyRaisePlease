#include "armes.h"

Armes::Armes(std::string aName, QRect aSprite, int aDamage, std::string aType):Items(aName, aSprite, aType), itsDamage(aDamage) {}

int Armes::getItsDamage()
{
    return itsDamage;
}
