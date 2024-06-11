#include "buff.h"

Buff::Buff(int anEffect, Items anItem):Items(anItem), itsEffect(anEffect) {}

int Buff::getItsEffect()
{
    return itsEffect;
}

