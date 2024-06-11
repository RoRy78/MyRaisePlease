#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QRect>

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
    void moveObstacle(int aX,int aY);
};
#endif // OBSTACLE_H
