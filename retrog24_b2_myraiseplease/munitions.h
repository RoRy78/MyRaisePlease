#ifndef MUNITIONS_H
#define MUNITIONS_H

#include "include.h"
#include "items.h"

class Munitions : public Items
{
private:
    int itsDamage;
public:
    Munitions(int aDamage, Items anItem);
};

#endif // MUNITIONS_H
