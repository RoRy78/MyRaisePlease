#include "consommable.h"

Consommable::Consommable(int anEffect, Items * anItem):Items( * anItem), itsEffect(anEffect) {}

int Consommable::getItsEffect()
{
    return itsEffect;
}
