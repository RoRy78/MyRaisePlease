#include "hero.h"

Hero::Hero():Avatar(QRect(600,400,96,96), 5, 6),itsMaxHealth(6), itsXSpeed(false), itsYSpeed(false), itsRight(false), itsLeft(false), itsUp(false), itsDown(false), itsAnimation(false) {}

void Hero::updatePosition(std::list<Obstacle *>* someObstacles)
{
    // Update horizontal speed based on movement flags
    itsXSpeed = itsSpeed * (itsRight - itsLeft);
    itsYSpeed = itsSpeed * (itsDown - itsUp);

    // Check for collisions with obstacles
    for (Obstacle* obstacle : *someObstacles)
    {
        // Create a fictive avatar to predict collisions
        QRect fictiveAvatar = itsAvatar;
        fictiveAvatar.translate(itsXSpeed, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
        // Continue adjusting position until no collision is detected
        while (!intersection.isEmpty())
        {
            // If vertical speed dominates or both are equal, adjust vertical speed
            if (abs(itsYSpeed / intersection.height()) >= abs(itsXSpeed / intersection.width()))
            {
                // Adjust vertical speed based on collision direction
                if (itsYSpeed > 0)
                    itsYSpeed -= intersection.height();
                else if (itsYSpeed < 0)
                    itsYSpeed += intersection.height();
            }
            else
            {
                // Adjust horizontal speed based on collision direction
                if (itsXSpeed > 0)
                    itsXSpeed -= intersection.width();
                else if (itsXSpeed < 0)
                    itsXSpeed += intersection.width();
            }

            // Recalculate intersection to check for new collisions after adjustment
            fictiveAvatar = itsAvatar;
            fictiveAvatar.translate(itsXSpeed, itsYSpeed);

            intersection = fictiveAvatar.intersected(obstacle->getRect());
        }
    }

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


void Hero::melee_attack(std::list<Ennemi*> * someEnnemies)
{
    for (Ennemi* ennemy : *someEnnemies)
    {
        // Create a fictive avatar to predict collisions
        QRect fictiveAvatar = itsAvatar;
        fictiveAvatar.translate(itsXSpeed+96, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(ennemy->getItsAvatar());
        // Continue adjusting position until no collision is detected
        while (!intersection.isEmpty())
        {
            // If vertical speed dominates or both are equal, adjust vertical speed
            if (abs(itsYSpeed / intersection.height()) >= abs(itsXSpeed / intersection.width()))
            {
                // Adjust vertical speed based on collision direction
                if (itsYSpeed > 0)
                    itsYSpeed -= intersection.height();
                else if (itsYSpeed < 0)
                    itsYSpeed += intersection.height();
            }
            else
            {
                // Adjust horizontal speed based on collision direction
                if (itsXSpeed > 0)
                    itsXSpeed -= intersection.width();
                else if (itsXSpeed < 0)
                    itsXSpeed += intersection.width();
            }

            // Recalculate intersection to check for new collisions after adjustment
            fictiveAvatar = itsAvatar;
            fictiveAvatar.translate(itsXSpeed, itsYSpeed);

            intersection = fictiveAvatar.intersected(obstacle->getRect());
        }
    }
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
