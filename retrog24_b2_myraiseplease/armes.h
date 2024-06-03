#ifndef ARMES_H
#define ARMES_H

#include <QRect>

#include "string"

#include "items.h"

class Armes : public Items
{
protected:
    int itsDamage;
public:
    Armes(std::string aName, QRect aSprite, int aDamage);
    int getItsDamage();
};

#endif // ARMES_H
