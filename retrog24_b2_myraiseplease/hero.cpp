#include "hero.h"


#include <QDebug>

Hero::Hero():Avatar(QRect(600,400,96,96), 12, 6),itsMaxHealth(6), itsXSpeed(false), itsYSpeed(false), itsRight(false), itsLeft(false), itsUp(false), itsDown(false), itsAnimation(POS1), itsCaCWeaponEquipped(CaC("poing", QRect(0, 0, 0 ,0), 1, 1)) {}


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

void Hero::setItsAnimation(animation animation)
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

void Hero::setItsHealth(int damage)
{
    itsHealth -= damage;
    hurt = HURTING;
}

void Hero::setItsHurt(hurtState hurtstate)
{
    hurt = hurtstate;
}

dir Hero::getItsDirection()
{
    return itsDirection;
}

animation Hero::getItsAnimation()
{
    return itsAnimation;
}

int Hero::getItsMaxHealth()
{
    return itsMaxHealth;
}

hurtState Hero::isHurt()
{
    return hurt;
}

QElapsedTimer Hero::getItsTimer()
{
    return itsTimer;
}

void Hero::startItsTimer()
{
    itsTimer.start();
}

qint64 Hero::itsTimeElapsed()
{
    return itsTimer.elapsed();
}

QElapsedTimer Hero::getItsAttackTimer()
{
    return itsAttackTimer;
}

qint64 Hero::itsAttackTimeElapsed()
{
    return itsAttackTimer.elapsed();
}

void Hero::setItsDirection(dir dir)
{
    itsDirection = dir;
}

void Hero::setItsAttacking(bool isAttacking)
{
    itsAttacking = isAttacking;
}

void Hero::melee_attack(std::list<Ennemi*> * someEnnemies)
{
    for (Ennemi* ennemy : *someEnnemies)
    {
        vector<QRect> vect;
        vect.push_back(QRect(itsAvatar.x()-96, itsAvatar.y(), 96, 96));
        vect.push_back(QRect(itsAvatar.x()+96, itsAvatar.y(), 96, 96));
        vect.push_back(QRect(itsAvatar.x(), itsAvatar.y()-96, 96, 96));
        vect.push_back(QRect(itsAvatar.x(), itsAvatar.y()+96, 96, 96));

        // Create a fictive avatar to simulate the range
        QRect fictiveAvatar = vect.at(itsDirection);

        qDebug() << ennemy->getItsHealth();
        itsAttacking = true;
        itsAttackTimer.start();
        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(ennemy->getItsAvatar());
        // Continue adjusting position until no collision is detected
        if(!intersection.isEmpty())
        {
            ennemy->getHurt(itsCaCWeaponEquipped.getItsDamage());
            if(ennemy->getItsHealth() <= 0)
                ennemy->setItsEtat();
        }
    }
}

bool Hero::isAttacking()
{
    return itsAttacking;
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
