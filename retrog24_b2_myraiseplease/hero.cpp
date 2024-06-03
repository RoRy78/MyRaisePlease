#include "hero.h"

<<<<<<< HEAD
Hero::Hero() {}

// void Hero::melee_attack(Cac *arme)
// {

// }

// void Hero::distance_attack(Dist *arme)
// {

// }
=======
Hero::Hero()
    :Avatar(QRect(0,0,100,100), 10, 6),itsMaxHealth(6), itsXSpeed(0), itsYSpeed(0), itsRight(false), itsLeft(false), itsUp(false), itsDown(false), itsAnimation(false)
{

}

void Hero::updatePosition()
{
    // Update horizontal speed based on movement flags
    itsXSpeed = itsRight - itsLeft;
    itsYSpeed = itsUp - itsDown;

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


void Hero::melee_attack(Cac *arme)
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
>>>>>>> origin/hero
