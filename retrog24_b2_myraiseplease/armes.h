#ifndef ARMES_H
#define ARMES_H

#include "items.h"

class Armes : public Items
{
protected:
    int itsDamage;
public:
    Armes(int aDamage);
    int getItsDamage();
};

#endif // ARMES_H
