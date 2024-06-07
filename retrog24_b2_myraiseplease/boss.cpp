#include "boss.h"

#include "cmath"

Boss::Boss(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * ItemsList) : Ennemi( ID, damage, aAvatar, aSpeed, aHealth,ItemsList), direction(0), isAttacking(false), currentIndex(0), itsAttack(none)
{
    detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
    detectionCooldownTimer.invalidate();
    add_point(itsAvatar.x()+1,itsAvatar.y());
    add_point(itsAvatar.x() + 500,itsAvatar.y());

    add_point(itsAvatar.x()+1 + 500,itsAvatar.y());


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
        QRect detectionZone;

        detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 192, itsAvatar.width(), itsAvatar.height()*2);

        if (detectionZone.intersects(aHero->getItsAvatar())) {


                aHero->setItsHealth(itsDamage);
                isAttacking = true;
                attackCooldownTimer.start(); // Reset the cooldown timer after the attack
                detectionTimer.invalidate();
                qDebug() << aHero->getItsHealth();

        }
    }
    // else{
    //     // Check for collisions with obstacles
    //     for (Obstacle *obstacle : *someObstacles) {
    //         // Create a fictive avatar to predict collisions
    //         QRect fictiveAvatar = *itsProjo;

    //         switch(itsProjoDirection)
    //         {
    //         case 0: fictiveAvatar.translate(-2, 0); break;
    //         case 1: fictiveAvatar.translate(2, 0); break;
    //         case 2: fictiveAvatar.translate(0, -2); break;
    //         case 3: fictiveAvatar.translate(0, 2); break;
    //         }

    //         // Find the intersection between the fictive avatar and the obstacle
    //         QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
    //         // Continue adjusting position until no collision is detected
    //         if(!intersection.isEmpty())
    //         {
    //             delete itsProjo;
    //             itsProjo = nullptr;
    //             isShooting();
    //             break;
    //         }

    //     }

    //     if (isShooting())
    //     {

    //         QRect fictiveAvatar = *itsProjo;

    //         switch(itsProjoDirection)
    //         {
    //         case 0: fictiveAvatar.translate(-2, 0); break;
    //         case 1: fictiveAvatar.translate(2, 0); break;
    //         case 2: fictiveAvatar.translate(0, -2); break;
    //         case 3: fictiveAvatar.translate(0, 2); break;
    //         }

    //         // Find the intersection between the fictive avatar and the obstacle
    //         QRect intersection = fictiveAvatar.intersected(aHero->getItsAvatar());

    //         // Continue adjusting position until no collision is detected
    //         if(!intersection.isEmpty())
    //         {
    //             delete itsProjo;
    //             itsProjo = nullptr;
    //             aHero->setItsHealth(1);
    //             cout << "HIT";
    //         }
    //     }

    //     if (isShooting())
    //     {
    //         switch(itsProjoDirection)
    //         {
    //         case 0: itsProjo->translate(-2, 0); break;
    //         case 1: itsProjo->translate(2, 0); break;
    //         case 2: itsProjo->translate(0, -2); break;
    //         case 3: itsProjo->translate(0, 2); break;
    //         }
    //     }
    // }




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

            if (heroDetection(aHero)) {
                attack(aHero, someObstacles);
            }
        }
        // if (!isAttacking) {

        //     if (currentIndex >= chemin.size()) {
        //         currentIndex = 0; // Reset to the start of the path
        //     }
        //     // Calculate the direction vector to the next point
        //     QPoint nextPoint = chemin[currentIndex];
        //     QPoint directionVector = nextPoint - itsAvatar.topLeft();

        //     // Normalize the direction vector
        //     double length = std::sqrt(directionVector.x() * directionVector.x() + directionVector.y() * directionVector.y());
        //     QPointF normalizedDirection(directionVector.x() / length, directionVector.y() / length);

        //     // Calculate the new position
        //     int newX = itsAvatar.left() + static_cast<int>(normalizedDirection.x() * itsSpeed);
        //     int newY = itsAvatar.top() + static_cast<int>(normalizedDirection.y() * itsSpeed);

        //     // Move the QRect to the new position
        //     itsAvatar.moveTo(newX, newY);

        //     // Check if we reached (or are very close to) the next point in the path
        //     if (std::abs(newX - nextPoint.x()) < itsSpeed && std::abs(newY - nextPoint.y()) < itsSpeed) {
        //         currentIndex++;
        //     }

        //     if (heroDetection(aHero)) {
        //         attack(aHero,someObstacles);
        //     }
        // }
        // else {
        //     if (attackCooldownTimer.isValid() && attackCooldownTimer.elapsed() >= 5000) {
        //         isAttacking = false;
        //         attackCooldownTimer.invalidate();
        //     }
        // }



    }
}

bool Boss::heroDetection(Hero *aHero)
{
    QRect detectionZone;
    detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width(), itsAvatar.height());
    if (detectionZone.intersects(aHero->getItsAvatar())) {

        if (!detectionTimer.isValid() || detectionTimer.elapsed() <= 10000) {
            detectionTimer.start();
            detectionCooldownTimer.start();
            isAttacking = true;
            itsAttack = cac;            // Start the timer
            return true;
        }
    }
    else {
        detectionTimer.invalidate();
        isAttacking = false;        // Invalidate the timer if hero is not in detection zone
    }

    if(itsAvatar.x() <= aHero->getItsAvatar().x() && aHero->getItsAvatar().x() <= itsAvatar.x() + 192)
    {
        if (!isShooting())
        {
            itsProjoDirection = itsDirection;
            itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
            itsAttack = dist;
            return true;
        }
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
    return (itsProjo != nullptr)?true : false;
}

typeOfAttack Boss::getItsAttack()
{
    return itsAttack;
}
