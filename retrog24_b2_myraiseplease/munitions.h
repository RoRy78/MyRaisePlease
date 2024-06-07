#ifndef MUNITIONS_H
#define MUNITIONS_H

#include "items.h"

class Munitions : public Items
{
private:
    int itsDamage;
public:
    Munitions(int aDamage, std::string aName, QRect aSprite);
    Munitions(int aDamage, Items * anItem);
};

#endif // MUNITIONS_H
