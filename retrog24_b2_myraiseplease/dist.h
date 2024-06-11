#ifndef DIST_H
#define DIST_H

#include "include.h"
#include "armes.h"
#include "munitions.h"

class Dist : public Armes
{
private:
    float itsSpeed;
    Munitions * itsMunitions = nullptr;
public:
    Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage, std::string aType = "DistWeapon");
    ~Dist();
    float getItsSpeed();
    Munitions * getItsAmmo();
    void setItsAmmo(Munitions * aAmmo);
};

#endif // DIST_H
