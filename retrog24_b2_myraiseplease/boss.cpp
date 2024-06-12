#include "boss.h"

Boss::Boss(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth) : Ennemi( ID, damage, aAvatar, aSpeed, aHealth), direction(0), isAttacking(false), currentIndex(0), itsAttack(none)
{
    detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
    detectionCooldownTimer.invalidate();
    add_point(itsAvatar.x()+5,itsAvatar.y());
    add_point(itsAvatar.x() + 500,itsAvatar.y());

    Items * aWeapon = new Items("pistoletAColle", QRect(1000, 600, 10*6, 10*6), "DistWeapon", 5, 2, true);
    itsItemsList->push_back(aWeapon);
}

void Boss::add_point(int x, int y)
{
    chemin.push_back(QPoint(x,y));
}

void Boss::setItsEtat()
{
    itsEtat = DEAD;
}

void Boss::attack(Hero *aHero, std::list<Obstacle*> * someObstacles)
{
    if(itsAttack == cac)
    {
        // QRect detectionZone;

        // detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 192, itsAvatar.width(), itsAvatar.height()*2);

        // if (detectionZone.intersects(aHero->getItsAvatar())) {
        //     aHero->setItsHealth(itsDamage);
        //     isAttacking = true;
        //     attackCooldownTimer.start(); // Reset the cooldown timer after the attack
        //     detectionTimer.invalidate();
        // }
        aHero->setItsHealth(itsDamage);
        isAttacking = false;
    }


}

void Boss::updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles)
{
    if(itsEtat == ALIVE)
    {
        if (isAttacking)
        {
            if (attackCooldownTimer.isValid() && attackCooldownTimer.elapsed() >= 1000) // 1 second cooldown
            {
                isAttacking = false;
                attackCooldownTimer.invalidate();
            }
        }
        else if (detectionCooldownTimer.isValid() && detectionCooldownTimer.elapsed() < 1000) // 2 seconds cooldown between detections
        {
            // Do nothing, just wait for the cooldown to finish
        }
        else
        {
            if (currentIndex >= chemin.size()) {
                currentIndex = 0; // Reset to the start of the path
            }
            // Calculate the direction vector to the next point
            QPoint nextPoint = chemin[currentIndex];
            QPoint directionVector = nextPoint - itsAvatar.topLeft();

            // Normalize the direction vector
            double length = std::sqrt(directionVector.x() * directionVector.x() + directionVector.y() * directionVector.y());
            QPointF normalizedDirection(directionVector.x() / length, directionVector.y() / length);

            // Calculate the new position
            int newX = itsAvatar.left() + static_cast<int>(normalizedDirection.x() * itsSpeed);
            int newY = itsAvatar.top() + static_cast<int>(normalizedDirection.y() * itsSpeed);

            // Move the QRect to the new position
            itsAvatar.moveTo(newX, newY);

            // Check if we reached (or are very close to) the next point in the path
            if (std::abs(newX - nextPoint.x()) < itsSpeed && std::abs(newY - nextPoint.y()) < itsSpeed) {
                currentIndex++;
            }

            direction = (direction + 1) % 80;

            if(itsID == 3)
            {
                if (heroDetection(aHero)) {
                    attack(aHero, someObstacles);
                }
            }
            else
            {
                if (heroDetection(aHero)) {
                }
            }


        }
    }
 }






bool Boss::heroDetection(Hero *aHero)
{
    if(itsID == 3)
    {
        QRect detectionZone;
        detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width() - 80, itsAvatar.height());
        if (detectionZone.intersects(aHero->getItsAvatar())) {

            if (detectionTimer.elapsed() >= 250) {
                detectionCooldownTimer.start();
                detectionTimer.restart();

                isAttacking = true;
                itsAttack = cac;            // Start the timer
                return true;
            }
        }
        else {
            detectionTimer.restart();
            isAttacking = false;        // Invalidate the timer if hero is not in detection zone
        }

        return false;
    }
    else if(itsID == 2)
    {
        QRect detectionZone(itsAvatar.x()+10, 0, 100, 1000);
        if (detectionZone.intersects(aHero->getItsAvatar()) && itsAvatar.y() < aHero->getItsAvatar().y())
        {
            direction = 0;
            if (detectionTimer.elapsed() >= 300)
            {
                detectionCooldownTimer.start();
                detectionTimer.restart();
                itsProjoDirection = direction;
                itsProjo = new QRect(itsAvatar.x()+72z, itsAvatar.y()+36, 2*6, 2*6);
                IsShooting = true;
                return true;
            }
        }
        else if(detectionZone.intersects(aHero->getItsAvatar()) && itsAvatar.y() > aHero->getItsAvatar().y())
        {
            direction = 1;
            if (detectionTimer.elapsed() >= 300)
            {
                detectionCooldownTimer.start();
                detectionTimer.restart();
                itsProjoDirection = direction;
                itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
                IsShooting = true;
                return true;
            }
        }
        else
        {
            detectionTimer.restart(); // Invalidate the timer if hero is not in detection zone
        }

        return false;
    }
    return false;

}


void Boss::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}

bool Boss::IsAttacking()
{
    return detectionTimer.isValid() && detectionTimer.elapsed() < 5000;
}

int Boss::getItsDirection()
{
    return direction;
}

bool Boss::isShooting()
{
    //return (itsProjo != nullptr)?true : false;
    return IsShooting;
}

typeOfAttack Boss::getItsAttack()
{
    return itsAttack;
}

void Boss::updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles)
{
    int projoSpeed = 7;
    for (Obstacle *obstacle : *someObstacles) {
        if (obstacle->getItsState() != THROUGH)
        {
            // Create a fictive avatar to predict collisions
            QRect fictiveAvatar = *itsProjo;

            switch(itsProjoDirection)
            {
            case 0: fictiveAvatar.translate(0, projoSpeed); break;
            case 1: fictiveAvatar.translate(0, -projoSpeed); break;
            }

            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
            // Continue adjusting position until no collision is detected
            if(!intersection.isEmpty())
            {

                delete itsProjo;
                itsProjo = nullptr;
                isShooting();
                IsShooting = false;
                break;
            }
        }

    }

    if (isShooting())
    {
        if(aHero->getItsHealth() > 0)
        {
            QRect fictiveAvatar = *itsProjo;

            switch(itsProjoDirection)
            {
            case 0: fictiveAvatar.translate(0, projoSpeed); break;
            case 1: fictiveAvatar.translate(0, -projoSpeed); break;
            }

            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(aHero->getItsAvatar());

            // Continue adjusting position until no collision is detected
            if(!intersection.isEmpty())
            {
                    delete itsProjo;
                itsProjo = nullptr;
                aHero->getHurt(itsDamage);
                IsShooting = false;

            }
        }

    }

    if (isShooting())
    {
        switch(itsProjoDirection)
        {
        case 0: itsProjo->translate(0, projoSpeed); break;
        case 1: itsProjo->translate(0, -projoSpeed); break;
        }
    }
}

QRect *Boss::getItsProjo()
{
    return itsProjo;
}
