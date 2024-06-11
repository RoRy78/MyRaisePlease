#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "include.h"

enum State{
    FIXED,
    MOVEABLE
};

class Obstacle
{
    QRect itsAvatar;
    State itsState;
public:
    Obstacle(State aState, int aX, int aY, int aWidth, int aHeight);
    QRect getRect();
    State getItsState();
};

#endif // OBSTACLE_H
