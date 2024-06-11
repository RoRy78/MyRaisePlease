#ifndef ARMES_H
#define ARMES_H

#include "include.h"
#include "items.h"

class Armes : public Items
{
protected:
    int itsDamage;
public:
    Armes(std::string aName, QRect aSprite, int aDamage, std::string aType);
    Armes(int aDamage, Items anItem);
    int getItsDamage();
};

#endif // ARMES_H
