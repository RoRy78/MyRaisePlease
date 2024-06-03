#ifndef DIST_H
#define DIST_H

#include "armes.h"
#include "munitions.h"

class Dist : public Armes
{
private:
    float itsSpeed;
    Munitions * itsMunitions;
public:
    Dist(float aSpeed, int aDamage);
    float getItsSpeed();
};

#endif // DIST_H
