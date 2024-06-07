#include "consommable.h"

Consommable::Consommable(int anEffect, std::string aName, QRect aSprite):Items(aName, aSprite), itsEffect(anEffect) {}

Consommable::Consommable(int anEffect, Items * anItem):Items( * anItem), itsEffect(anEffect) {}

int Consommable::getItsEffect()
{
    return itsEffect;
}
