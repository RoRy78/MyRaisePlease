#include "obstacle.h"

Obstacle::Obstacle()
{

}

QRect Obstacle::getRect()
{
    return itsAvatar;
}

State Obstacle::getItsState()
{
    return itsState;
}
