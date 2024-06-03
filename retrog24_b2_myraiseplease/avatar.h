#ifndef AVATAR_H
#define AVATAR_H

#include <QRect>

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
};

#endif // AVATAR_H
