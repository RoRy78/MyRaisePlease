#include "dist_ennemi.h"
#include <cmath>
#include <QDebug>

Dist_Ennemi::Dist_Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth)
    : Ennemi(ID, damage, aAvatar, aSpeed, aHealth), direction(0), isAttacking(false), currentIndex(0)
{
    detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
    detectionCooldownTimer.invalidate();
    add_point(itsAvatar.x() + 5, itsAvatar.y());
    add_point(itsAvatar.x() + 500, itsAvatar.y());
}

void Dist_Ennemi::updatePosition(Hero *aHero, std::list<Obstacle *> *someObstacles)
{
    if (itsEtat == ALIVE)
    {
        if (isShooting())
        {
            if (attackCooldownTimer.isValid() && attackCooldownTimer.elapsed() >= 1000) // 1 second cooldown
            {
                isAttacking = false;
                attackCooldownTimer.invalidate();
            }
        }
        else if (detectionCooldownTimer.isValid() && detectionCooldownTimer.elapsed() < 1000) // 1 second cooldown between detections
        {
            // Do nothing, just wait for the cooldown to finish
        }
        else
        {
            if (currentIndex >= chemin.size())
            {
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
            if (std::abs(newX - nextPoint.x()) < itsSpeed && std::abs(newY - nextPoint.y()) < itsSpeed)
            {
                currentIndex++;
            }

            if (heroDetection(aHero))
            {
               //attack(aHero, someObstacles);
            }
        }
    }
}

void Dist_Ennemi::attack(Hero *aHero, std::list<Obstacle *> *someObstacles)
{
    if (IsAttacking())
    {
        for (Obstacle *obstacle : *someObstacles)
        {
            if (itsProjo && itsProjo->intersects(obstacle->getRect()))
            {
                delete itsProjo;
                itsProjo = nullptr;
                isAttacking = false;
                return;
            }
        }

        if (itsProjo && itsProjo->intersects(aHero->getItsAvatar()))
        {
            delete itsProjo;
            itsProjo = nullptr;
            aHero->setItsHealth(itsDamage);
            isAttacking = false;
        }
    }
    else
    {
        isAttacking = true;
        attackCooldownTimer.start();
        itsProjoDirection = direction;
        itsProjo = new QRect(itsAvatar.x() + itsAvatar.width() / 2 - 6, itsAvatar.y() + itsAvatar.height() / 2 - 6, 2 * 6, 2 * 6);
    }
}

bool Dist_Ennemi::heroDetection(Hero *aHero)
{
    QRect detectionZone(itsAvatar.x(), 0, itsAvatar.width(), 1000);
    QRect detectionZone2(0, itsAvatar.y(), 2000, 100);
    if (detectionZone.intersects(aHero->getItsAvatar()) && itsAvatar.y() < aHero->getItsAvatar().y())
    {
        direction = 0;
        if (detectionTimer.elapsed() >= 300)
        {
            detectionCooldownTimer.start();
            detectionTimer.restart();
            itsProjoDirection = direction;
            itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
            isAttacking = true;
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
            isAttacking = true;
            return true;
        }
    }
    else if (detectionZone2.intersects(aHero->getItsAvatar()) && itsAvatar.x() > aHero->getItsAvatar().x())
    {

        direction = 2;
        if (detectionTimer.elapsed() >= 300)
        {
            qDebug() << "detecte";
            detectionCooldownTimer.start();
            detectionTimer.restart();
            itsProjoDirection = direction;
            itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
            isAttacking = true;
            return true;
        }
    }
    else if(detectionZone2.intersects(aHero->getItsAvatar()) && itsAvatar.x() < aHero->getItsAvatar().x())

   {
            direction = 3;
            if (detectionTimer.elapsed() >= 300)
            {
                detectionCooldownTimer.start();
                detectionTimer.restart();
                itsProjoDirection = direction;
                itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
                isAttacking = true;
                return true;
            }
    }
    else
    {
        detectionTimer.restart(); // Invalidate the timer if hero is not in detection zone
    }


//    if (detectionZone2.intersects(aHero->getItsAvatar()) && itsAvatar.x() > aHero->getItsAvatar().x())
//    {

//        direction = 2;
//        if (detectionTimer.elapsed() >= 300)
//        {
//            qDebug() << "detecte";
//            detectionCooldownTimer.start();
//            detectionTimer.restart();
//            itsProjoDirection = direction;
//            itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
//            isAttacking = true;
//            return true;
//        }
//    }
//    else if(detectionZone2.intersects(aHero->getItsAvatar()) && itsAvatar.x() > aHero->getItsAvatar().x())
//    {
//        direction = 3;
//        if (detectionTimer.elapsed() >= 300)
//        {
//            detectionCooldownTimer.start();
//            detectionTimer.restart();
//            itsProjoDirection = direction;
//            itsProjo = new QRect(itsAvatar.x()+36, itsAvatar.y()+36, 2*6, 2*6);
//            isAttacking = true;
//            return true;
//        }
//    }
//    else
//    {
//        detectionTimer.restart(); // Invalidate the timer if hero is not in detection zone
//    }
    return false;
}

void Dist_Ennemi::add_point(int x, int y)
{
    chemin.push_back(QPoint(x, y));
}

void Dist_Ennemi::startItsHurtTimer()
{
    itsHurtTimer.start();
}

qint64 Dist_Ennemi::itsTimeHurtElapsed()
{
    return itsHurtTimer.elapsed();
}

int Dist_Ennemi::getItsDirection()
{
    return direction;
}

bool Dist_Ennemi::IsAttacking()
{
    return itsProjo != nullptr;
}

QElapsedTimer Dist_Ennemi::getItsHurtTimer()
{
    return itsHurtTimer;
}

ennemiHurtState Dist_Ennemi::isHurt()
{
    return hurt;
}

int Dist_Ennemi::getItsDetectionTimer()
{
    return detectionTimer.elapsed();
}

QRect *Dist_Ennemi::getItsProjo()
{
    return itsProjo;
}

void Dist_Ennemi::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}

void Dist_Ennemi::setItsHurt(ennemiHurtState hurtState)
{
    hurt = hurtState;
}

void Dist_Ennemi::setItsEtat()
{
    itsEtat = DEAD;
}

void Dist_Ennemi::updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles)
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
                isAttacking = false;
                qDebug() << " Plus attaque";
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
                    qDebug() << "Touché";
                    delete itsProjo;
                    itsProjo = nullptr;
                    aHero->getHurt(itsDamage);
                    isAttacking = false;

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

bool Dist_Ennemi::isShooting()
{
    //return itsProjo != nullptr;
    return isAttacking;
}


