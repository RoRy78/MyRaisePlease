#include "consommable.h"

Consommable::Consommable(int anEffect, std::string aName, QRect aSprite):Items(aName, aSprite), itsEffect(anEffect) {}

int Consommable::getItsEffect()
{
    return itsEffect;
}
