#ifndef CONSOMMABLE_H
#define CONSOMMABLE_H

#include "include.h"
#include "items.h"

class Consommable : public Items
{
private:
    int itsEffect;
public:
    Consommable(int anEffect, Items anItem);
    int getItsEffect();
};

#endif // CONSOMMABLE_H
