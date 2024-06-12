#ifndef AVATAR_H
#define AVATAR_H

#include "include.h"

enum dir{
    RIGHT,
    DOWN,
    LEFT,
    UP

//    LEFT,
//    RIGHT,
//    UP,
//    DOWN
};

class Avatar
{
protected:
    QRect itsAvatar;
    float itsSpeed;
    int itsHealth;
public:
    Avatar(QRect aAvatar, float aSpeed, int aHealth);
    QRect getItsAvatar();
    int getItsHealth();
    void getHurt(int aDamage);
    void setItsSpeed(int aMultiplier);
};

#endif // AVATAR_H
