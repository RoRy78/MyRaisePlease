#ifndef ARMES_H
#define ARMES_H

#include <QRect>
#include <iostream>
using namespace std;

#include "items.h"

class Armes : public Items
{
protected:
    int itsDamage;
public:
    Armes(string aName, QRect aSprite, int aDamage, std::string aType);
    int getItsDamage();
};

#endif // ARMES_H
