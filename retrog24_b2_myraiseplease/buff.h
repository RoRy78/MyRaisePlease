#ifndef BUFF_H
#define BUFF_H

#include "items.h"
#include "string"

class Buff : public Items
{
private:
    int itsEffect;
public:
    Buff(int anEffect, std::string aName, QRect aSprite);
};

#endif // BUFF_H
