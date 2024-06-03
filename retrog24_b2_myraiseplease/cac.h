#ifndef CAC_H
#define CAC_H

#include "armes.h"

class CaC : public Armes
{
private:
    int itsRange;
public:
    CaC(int aRange, int aDamage);
    int getItsRange();
};

#endif // CAC_H
