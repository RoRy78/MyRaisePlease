#ifndef BUFF_H
#define BUFF_H

#include "include.h"
#include "items.h"

class Buff : public Items
{
private:
    int itsEffect;
public:
    Buff(int anEffect, Items anItem);
    int getItsEffect();
};

#endif // BUFF_H
