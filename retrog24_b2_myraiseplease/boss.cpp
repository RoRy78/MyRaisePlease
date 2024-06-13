#include "boss.h"

Boss::Boss(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int nbBadge) : Ennemi( ID, damage, aAvatar, aSpeed, aHealth, nbBadge), direction(0), isAttacking(false), currentIndex(0), itsAttack(none)
{
    detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
    detectionCooldownTimer.invalidate();


    if(itsID == 100)
    {
        Items * aWeapon = new Items("agrafeuse", QRect(1000, 600, 10*6, 10*6), "DistWeapon", 20, 1, true);
        Items * aBuff = new Items("buffDeVie", QRect(1000, 600, 10*6, 10*6), "Buff", 2, 1, true);
        itsItemsList->push_back(aWeapon);
        itsItemsList->push_back(aBuff);
        add_point(itsAvatar.x()+5,itsAvatar.y());
        add_point(itsAvatar.x() + 500,itsAvatar.y());
    }
    else if(itsID == 101)
    {
        Items * anWeapon = new Items("Stylo bic", QRect(1000, 600, 10*6, 10*6),"CaCWeapon", 1, 2, true);
        Items * aBuff = new Items("buffDeVie", QRect(1000, 600, 10*6, 10*6), "Buff", 2, 1, true);
        itsItemsList->push_back(anWeapon);
        itsItemsList->push_back(aBuff);
        add_point(itsAvatar.x()+5,itsAvatar.y());
        add_point(itsAvatar.x() + 500,itsAvatar.y());
    }
    else
    {
        add_point(itsAvatar.x()+5,itsAvatar.y());
        add_point(itsAvatar.x() + 800,itsAvatar.y());
        add_point(itsAvatar.x()+800,itsAvatar.y()+400);
        add_point(itsAvatar.x(),itsAvatar.y()+800);
    }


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
        if(itsID != 102)
        {
                //qDebug()<<itsHealth;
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

                    if(itsID == 100)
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
        else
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

                    // Directly move towards the hero when health is low
                QPoint heroPosition = aHero->getItsAvatar().topLeft(); // Assume aHero has a method topLeft() that returns its position as a QPoint

                int heroX = heroPosition.x()-60;
                int heroY = heroPosition.y() ;
                int avatarX = itsAvatar.left();
                int avatarY = itsAvatar.top();

                bool isBlocked = false; // Flag to indicate if the enemy is blocked

                if (avatarX != heroX)
                {
                    // Move horizontally towards the hero
                    int newX = avatarX + ((heroX > avatarX) ? itsSpeed : -itsSpeed);
                    direction = (newX > avatarX) ? 0 : 1;

                    // Ensure we don't overshoot the hero's position
                    if ((heroX > avatarX && newX > heroX) || (heroX < avatarX && newX < heroX))
                    {
                        newX = heroX;
                    }

                    QRect fictiveAvatar = itsAvatar;
                    fictiveAvatar.moveLeft(newX);

                    for (Obstacle* obstacle : *someObstacles)
                    {
                        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());

                        if (!intersection.isEmpty() && !(obstacle->getItsState() == DETECTION))
                        {
                            isBlocked = true;
                            break;
                        }
                    }

                    if (!isBlocked)
                    {
                        itsAvatar.moveLeft(newX);
                    }
                }
                else if (avatarY != heroY)
                {
                    // Move vertically towards the hero
                    int newY = avatarY + ((heroY > avatarY) ? itsSpeed : -itsSpeed);
                    direction = (newY > avatarY) ? 2 : 3;

                    // Ensure we don't overshoot the hero's position
                    if ((heroY > avatarY && newY > heroY) || (heroY < avatarY && newY < heroY))
                    {
                        newY = heroY;
                    }

                    QRect fictiveAvatar = itsAvatar;
                    fictiveAvatar.moveTop(newY);

                    for (Obstacle* obstacle : *someObstacles)
                    {
                        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());

                        if (!intersection.isEmpty() && !(obstacle->getItsState() == DETECTION))
                        {
                            isBlocked = true;
                            break;
                        }
                    }

                    if (!isBlocked)
                    {
                        itsAvatar.moveTop(newY);
                    }
                }

                if (heroDetection(aHero) && !isBlocked)
                {
                    attack(aHero, someObstacles);
                }

            }


        }

    }

}






bool Boss::heroDetection(Hero *aHero)
{
    if(itsID == 100)
    {
        QRect detectionZone;
        detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width() - 80, itsAvatar.height());
        if (detectionZone.intersects(aHero->getItsAvatar())) {

            if (detectionTimer.elapsed() >= 400) {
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
    else if(itsID == 101)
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
                itsProjo = new QRect(itsAvatar.x()+72, itsAvatar.y()+36, 2*6, 2*6);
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
    else
    {
        QRect detectionZone;
        QRect detectionZone2(itsAvatar.x(), itsAvatar.y(), itsAvatar.width(), itsAvatar.height());


        int sizeOfDetection = 20;

        switch(direction)
        {
        case 0: detectionZone = QRect(itsAvatar.x() - sizeOfDetection, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
        case 1: detectionZone = QRect(itsAvatar.x() + sizeOfDetection, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
        case 2: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - sizeOfDetection, itsAvatar.width(), itsAvatar.height()); break;
        case 3: detectionZone = QRect(itsAvatar.x() , itsAvatar.y() + sizeOfDetection, itsAvatar.width(), itsAvatar.height()); break;
        default: return false;
        }

        //qDebug() << detectionTimer.elapsed();

        if (detectionZone.intersects(aHero->getItsAvatar()))
        {
            // timer detection
            if (detectionTimer.elapsed() >= 100)
            {
                detectionCooldownTimer.start();
                detectionTimer.restart();
                isAttacking = true;// Start the timer
                return true;
            }
        }
        else if(detectionZone2.intersects(aHero->getItsAvatar()))
        {
            if (detectionTimer.elapsed() >= 100)
            {
                detectionCooldownTimer.start();
                detectionTimer.restart();
                itsAttack = cac;
                isAttacking = true;// Start the timer
                return true;
            }
        }
        else
        {
            isAttacking = false;
            detectionTimer.restart();  // Invalidate the timer if hero is not in detection zone
        }
        return false;
    }

}


void Boss::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}

bool Boss::IsAttacking()
{
    //return detectionTimer.isValid() && detectionTimer.elapsed() < 5000;
    return detectionTimer.elapsed() >= 300;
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
    int projoSpeed = 10;
    for (Obstacle *obstacle : *someObstacles) {
        if (obstacle->getItsState() != THROUGH)
        {
            // Create a fictive avatar to predict collisions
            QRect fictiveAvatar = *itsProjo;

            switch(itsProjoDirection)
            {
            case 0: fictiveAvatar.translate(0, projoSpeed); break;
            case 1: fictiveAvatar.translate(0, -projoSpeed); break;
            case 2: fictiveAvatar.translate(-projoSpeed, 0); break;
            case 3: fictiveAvatar.translate(projoSpeed, 0); break;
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
            case 2: fictiveAvatar.translate(-projoSpeed, 0); break;
            case 3: fictiveAvatar.translate(projoSpeed, 0); break;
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
        case 2: itsProjo->translate(-projoSpeed, 0); break;
        case 3: itsProjo->translate(projoSpeed, 0); break;
        }
    }
}

QRect *Boss::getItsProjo()
{
    return itsProjo;
}
