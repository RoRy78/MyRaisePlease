#ifndef CONSOMMABLE_H
#define CONSOMMABLE_H

#include "items.h"
#include "string"

class Consommable : public Items
{
private:
    int itsEffect;
public:
    Consommable(int anEffect, std::string aName, QRect aSprite);
    int getItsEffect();
};

#endif // CONSOMMABLE_H
