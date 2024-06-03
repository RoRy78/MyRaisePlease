#include "hero.h"

#include <QDebug>

Hero::Hero()
    :Avatar(QRect(600,400,96,96), 5, 6),itsMaxHealth(6), itsXSpeed(false), itsYSpeed(false), itsRight(false), itsLeft(false), itsUp(false), itsDown(false), itsAnimation(false)
{

}

void Hero::updatePosition(std::list<Obstacle *>* someObstacles)
{
    // Update horizontal speed based on movement flags
    itsXSpeed = itsSpeed * (itsRight - itsLeft);
    itsYSpeed = itsSpeed * (itsDown - itsUp);

    // Check for collisions with obstacles

    // Move the avatar by the adjusted speeds
    itsAvatar.translate(itsXSpeed, itsYSpeed);
}

/**
 * @function moveUp
 * @brief Activer le mouvement vers le haut
 */

void Hero::moveUp(bool enable)
{
    itsUp = enable;
}

void Hero::moveDown(bool enable)
{
    itsDown = enable;
}

void Hero::moveRight(bool enable)
{
    itsRight = enable;
}

void Hero::moveLeft(bool enable)
{
    itsLeft = enable;
}

void Hero::setItsAnimation(bool animation)
{
    itsAnimation = animation;
}

int Hero::getItsXSpeed()
{
    return itsXSpeed;
}

int Hero::getItsYSpeed()
{
    return itsYSpeed;
}


void Hero::melee_attack(CaC *arme)
{

}

void Hero::distance_attack(Dist *arme)
{

}
void Hero::useConsommable()
{

}

void Hero::collect(Items *item)
{

}

void Hero::interact()
{

}

void Hero::buy()
{

}
