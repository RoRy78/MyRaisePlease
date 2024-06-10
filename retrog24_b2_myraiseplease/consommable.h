#ifndef CONSOMMABLE_H
#define CONSOMMABLE_H

#include "items.h"
#include "string"

class Consommable : public Items
{
private:
    int itsEffect;
public:
    Consommable(int anEffect, Items * anItem);
    int getItsEffect();
};

#endif // CONSOMMABLE_H
