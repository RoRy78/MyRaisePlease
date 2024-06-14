#include "avatar.h"

Avatar::Avatar(QRect aAvatar, float aSpeed, int aHealth):itsAvatar(aAvatar), itsSpeed(aSpeed), itsHealth(aHealth) {}

QRect Avatar::getItsAvatar()
{
    return itsAvatar;
}

int Avatar::getItsHealth()
{
    return itsHealth;
}

void Avatar::getHurt(int aDamage)
{
    itsHealth -= aDamage;
}

void Avatar::setItsSpeed(int aMultiplier)
{
    itsSpeed /= aMultiplier;
}

