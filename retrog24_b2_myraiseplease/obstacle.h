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
    Obstacle();
    QRect getRect();
    State getItsState();
};
#endif // OBSTACLE_H
