#include "hero.h"

#include <QDebug>

Hero::Hero()
    : Avatar(QRect(1110, 750, 80, 80), 6, 6),
    itsMaxHealth(6),
    itsXSpeed(false),
    itsYSpeed(false),
    itsRight(false),
    itsLeft(false),
    itsUp(false),
    itsDown(false),
    itsAnimation(POS1),
    itsCaCWeaponEquipped(new CaC("poing", QRect(0, 0, 0, 0), 1, 1)),
    itsDistWeaponEquipped(new Dist("bazinga", QRect(0, 0, 0, 0), 20, 2))
{
    itsAttackTimer.invalidate();
}

Hero::~Hero()
{
    delete itsCaCWeaponEquipped;
    delete itsDistWeaponEquipped;
    delete itsConsoEquipped;
}

void Hero::updatePosition(std::list<Obstacle *>* someObstacles, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * someItems)
{
    // Update horizontal speed based on movement flags
    itsXSpeed = itsSpeed * (itsRight - itsLeft);
    itsYSpeed = itsSpeed * (itsDown - itsUp);

    for (std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * item : *someItems)
    {

        // Create a fictive avatar to predict collisions
        QRect fictive_item = itsAvatar;
        fictive_item.translate(itsXSpeed, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection_item = fictive_item.intersected(item->first.first.first->getItsQRect());

        // Continue adjusting position until no collision is detected
        if (!intersection_item.isEmpty())
        {
            std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * heroItem = item;
            collect(heroItem);
            item->second = false;
        }
    }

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
    isObstacleMoveable(someObstacles);

    // Move the avatar by the adjusted speeds
    itsAvatar.translate(itsXSpeed, itsYSpeed);
}

void Hero::isObstacleMoveable(std::list<Obstacle *> *someObstacles)
{
    for (Obstacle* obstacle : *someObstacles)
    {
        // Create a fictive avatar to predict collisions
        QRect fictiveAvatar = itsAvatar;
        fictiveAvatar.translate(itsXSpeed, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());

        while (!intersection.isEmpty())
        {
            if (obstacle->getItsState() ==FIXED)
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
            }
            else if (obstacle->getItsState() == MOVEABLE)
            {
                // Move the obstacle in the direction of the hero's movement
                if (abs(itsYSpeed / intersection.height()) >= abs(itsXSpeed / intersection.width()))
                {
                    if (itsYSpeed > 0)
                        obstacle->getRect().translate(0, intersection.height());
                    else if (itsYSpeed < 0)
                        obstacle->getRect().translate(0, -intersection.height());
                }
                else
                {
                    if (itsXSpeed > 0)
                        obstacle->getRect().translate(intersection.width(), 0);
                    else if (itsXSpeed < 0)
                        obstacle->getRect().translate(-intersection.width(), 0);
                }
            }

            // Recalculate intersection to check for new collisions after adjustment
            fictiveAvatar = itsAvatar;
            fictiveAvatar.translate(itsXSpeed, itsYSpeed);
            intersection = fictiveAvatar.intersected(obstacle->getRect());
        }
    }
}

void Hero::updateProjoPosition(std::list<Obstacle *>* someObstacles, std::list<Ennemi*> * someEnnemies)
{
// Check for collisions with obstacles
      for (Obstacle *obstacle : *someObstacles) {
        // Create a fictive avatar to predict collisions
        QRect fictiveAvatar = *itsProjo;

        switch(itsProjoDirection)
        {
        case 0: fictiveAvatar.translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 1: fictiveAvatar.translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 2: fictiveAvatar.translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
        case 3: fictiveAvatar.translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
        }

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
        // Continue adjusting position until no collision is detected
        if(!intersection.isEmpty())
        {
            delete itsProjo;
            itsProjo = nullptr;
            isShooting();
            break;
        }

    }

    if (isShooting())
    {
        for (Ennemi* ennemi : *someEnnemies)
        {
            if(ennemi->getItsEtat() == ALIVE)
            {
                QRect fictiveAvatar = *itsProjo;

                switch(itsProjoDirection)
                {
                case 0: fictiveAvatar.translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
                case 1: fictiveAvatar.translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
                case 2: fictiveAvatar.translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
                case 3: fictiveAvatar.translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
                }

                // Find the intersection between the fictive avatar and the obstacle
                QRect intersection = fictiveAvatar.intersected(ennemi->getItsAvatar());

                // Continue adjusting position until no collision is detected
                if(!intersection.isEmpty())
                {
                    delete itsProjo;
                    itsProjo = nullptr;
                    ennemi->getHurt(itsDistWeaponEquipped->getItsDamage());
                    ennemi->setItsHurt(E_HURTING);
                    if(ennemi->getItsHealth() <= 0)
                        ennemi->setItsEtat();
                    break;
                }
            }// Create a fictive avatar to predict collisions
        }
    }

    if (isShooting())
    {
        switch(itsProjoDirection)
        {
        case 0: itsProjo->translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 1: itsProjo->translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 2: itsProjo->translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
        case 3: itsProjo->translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
        }
    }
}

void Hero::distance_attack()
{
    if (!isShooting())
    {
        itsProjoDirection = itsDirection;
        itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
    }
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

std::pair<Consommable *, int> * Hero::getItsConsoEquipped()
{
    return itsConsoEquipped;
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

void Hero::invalidateItsAttackTimer()
{
    itsAttackTimer.invalidate();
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
    if (!itsAttackTimer.isValid())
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

            itsAttacking = true;
            itsAttackTimer.start();
            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(ennemy->getItsAvatar());
            // Continue adjusting position until no collision is detected
            if(!intersection.isEmpty())
            {
                ennemy->getHurt(itsCaCWeaponEquipped->getItsDamage());
                ennemy->setItsHurt(E_HURTING);
                if(ennemy->getItsHealth() <= 0)
                {
                    ennemy->setItsEtat();
                }
            }
        }
    }
}

bool Hero::isAttacking()
{
    return itsAttacking;
}

bool Hero::isShooting()
{
    return (itsProjo != nullptr)?true : false;
}

int Hero::isChangingSalle()
{
    if(itsAvatar.x()<6*96)
    {
        itsAvatar.moveTo(17*96,5*96);
        return 4;
    }
    else if (itsAvatar.x() > 18*96)
    {
        itsAvatar.moveTo(6*96,5*96);
        return 2;
    }
    else if (itsAvatar.y() < 2*96)
    {
        itsAvatar.moveTo(11.5*96,8*96);
        return 1;

    }
    else if (itsAvatar.y() > 9*96)
    {
        itsAvatar.moveTo(11.5*96,2*96);
        return 3;
    }
    else
    {
        return 0;
    }
}

QRect * Hero::getItsProjo()
{
    return itsProjo;
}

void Hero::useConsommable()
{
    if (itsConsoEquipped != nullptr and itsHealth > 0)
    {
        if (itsConsoEquipped->second > 0)
        {
            if (itsHealth == itsMaxHealth)
            {
                return;
            }

            itsHealth+=itsConsoEquipped->first->getItsEffect();
            itsConsoEquipped->second -= 1;
            qDebug() << itsConsoEquipped->second;

            if (itsHealth >= itsMaxHealth)
            {
                itsHealth = itsMaxHealth;
            }

            if (itsConsoEquipped->second == 0)
            {
                for (std::pair<Consommable *, int> * item : itsConso)
                {
                    if (item->second != 0)
                    {
                        itsConsoEquipped = item;
                    }
                }
            }
        }
    }
}

void Hero::collect(std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * item)
{
    if (item->second)
    {
        if (item->first.first.second == "P11Consommable")
        {
            for (std::pair<Consommable *, int> * heroItem : itsConso)
            {
                if(item->first.first.first->getItsName() == heroItem->first->getItsName())
                {
                    heroItem->second += item->first.second.second;
                    qDebug() << heroItem->second;
                    return ;
                }
            }

            std::pair<Consommable *, int> * aPair = new std::pair<Consommable *, int>;
            Consommable * aConso = new Consommable(item->first.second.first, item->first.first.first);
            aPair->first = aConso;
            aPair->second = item->first.second.second;
            itsConso.push_back(aPair);

            qDebug() << aPair->second;

            if (itsConsoEquipped == nullptr)
            {
                itsConsoEquipped = itsConso.at(0);
            }
        }

        // else
        // {
        //     std::pair<Munitions *, int> * aPair = new std::pair<Munitions *, int>;
        //     Munitions * aConso = new Consommable(item->first.second.first, item->first.first.first);
        //     aPair->first = aConso;
        //     aPair->second = item->first.second.second;
        //     itsConso.push_back(aPair);
        // }
    }

}

void Hero::interact()
{

}

void Hero::buy()
{

}
