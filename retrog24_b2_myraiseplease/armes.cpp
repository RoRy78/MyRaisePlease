#include "armes.h"

Armes::Armes(std::string aName, QRect aSprite, int aDamage, std::string aType):Items(aName, aSprite, aType), itsDamage(aDamage) {}

Armes::Armes(int aDamage, Items anItem):Items(anItem), itsDamage(aDamage) {}

int Armes::getItsDamage()
{
    return itsDamage;
}
