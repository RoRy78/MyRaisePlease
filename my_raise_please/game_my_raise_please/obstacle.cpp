#include "obstacle.h"

Obstacle::Obstacle(State aState, int aX, int aY, int aWidth, int aHeight):itsAvatar(QRect(aX, aY, aWidth, aHeight)), itsState(aState) {}

QRect Obstacle::getRect()
{
    return itsAvatar;
}

State Obstacle::getItsState()
{
    return itsState;
}

void Obstacle::moveObstacle(int aX, int aY)
{
 itsAvatar.translate(aX, aY);
}
