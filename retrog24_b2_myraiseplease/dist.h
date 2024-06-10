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
    Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage, std::string aType = "DistWeapon");
    float getItsSpeed();
};

#endif // DIST_H
